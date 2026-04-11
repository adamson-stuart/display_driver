#define STM8S007
#include "stm8s.h"
#include "uart.h"
#include <string.h>
#include <stdio.h>

// Debugging only - remove at end
char status[128];

// Circular buffer used to hold data we are forwarding on the serial links.  In theory a max of 1 byte should be 
// needed but lets play safe.  In we buffer more that 10 bytes we will just overflow.
#define MAX_BUFFER_SIZE 10
unsigned char buffer[MAX_BUFFER_SIZE];
// Read and write positions on the buffer
unsigned char read_buffer_position;
unsigned char write_buffer_position;
unsigned char message_start_position;
// Flag to indicate that we have received a full message
unsigned char message_received;
// Full message we have recevied
char message[MAX_BUFFER_SIZE+1];

/*
 * Bit mask for the 7 segment display
 *
 *    |-- 0x01 --|
 *    |          |
 *   0x02       0x04 
 *    |          |
 *    |-- 0x08 --|
 *    |          |
 *   0x10       0x20
 *    |          |
 *    |-- 0x40 --|
 */
const unsigned char letters[]={0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08,
                  0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08,
                  0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08,
                  0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08,
                  0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x77, 0x24, 0x5D, 0x6D, 0x2E, 0x6B, 0x7A, 0x25,
                  0x7F, 0x2F, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08,
                  0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08,
                  0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08,
                  0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08,
                  0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08,
                  0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08,
                  0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08,
                  0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08,
                  0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08,
                  0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08,
                  0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08, 0x08};

/*
 * Setup GPIO pins.  Here we will set the first 7 pins of port B for output
 * for the 7 segment display and pins 1, 2 and 3 of port D for input.  This will be
 * connected to jumpers on the board so we can set the dispaly ID (max of 7 displays!)
 */
void setup_gpio(void) {
    // Configure first 7 of PORT B for output - this will drive the display
    CONFIGURE_PORT_PIN_OUTPUT(GPIO_PORT_B,0x7F);

    // Configure pins 1, 2 and 3 of PORTD for input - this will identify which panel we are
    CONFIGURE_PORT_PIN_INPUT(GPIO_PORT_D,0x7);
}

/*
 * Set the serials ports.  We will read instructions from UART1 and relay out 
 * instructions on UART3
 */
void setup_uarts(void) {
    read_buffer_position = 0;
    write_buffer_position = 0;
    message_start_position = 0;
    message_received = 0;
    memset(message,0,MAX_BUFFER_SIZE+1);
    UART1_CR2 = UART_CR2_REN; // Enable both TX and RX - this will pull TX high when we arn't sending data to stop it floating
    UART1_CR3 &= ~(UART_CR3_STOP1 | UART_CR3_STOP2); // 1 stop bit
    UART1_BRR2 = 0x03; UART1_BRR1 = 0x68;  // 9600 baud
    UART3_CR2 = UART_CR2_TEN; // Enable both TX and RX.
    UART3_CR3 &= ~(UART_CR3_STOP1 | UART_CR3_STOP2); // 1 stop bit
    UART3_BRR2 = 0x03; UART3_BRR1 = 0x68;  // 9600 baud

    // Once we are configured we need to enable interrupts - otherwise we'll never do anything
    enableInterrupts();
}

/*
 * Copy from rolling input buffer into destination
 */
void loop_copy(char *source, int length, int start, int end, char *destination) {
    if (start < end) {
        memcpy(destination,source+start,end-start);
        destination[(end-start)+1]=0;
    } else {
        memcpy(destination,source+start,length - start);
        memcpy(destination+(length-start),source,end);
        destination[(length-start+end)+1]=0;
    }
}

// Interrupt handler for UART1.  This is the UART which receives data
ISR(uart1_read, UART1_R_RXNE_vector) {
    // If RXNE is set then we can read more data
    if (UART1_SR & UART_SR_RXNE) {
        buffer[write_buffer_position] = UART1_DR;
        if (buffer[write_buffer_position] == '\r') {
            loop_copy(buffer, MAX_BUFFER_SIZE,message_start_position, write_buffer_position, message); 
            message_received = 1;
        }
        write_buffer_position++;
        if (write_buffer_position >= MAX_BUFFER_SIZE) {
                write_buffer_position = 0;
        }
        message_start_position  = write_buffer_position;
        // Enable interrupts on writing UART - this will signal UART3 that it can do something
        SETBIT(UART3_CR2, UART_CR2_TIEN);
    }
}
// Interrupt handler for UART3.  This is the UART which sends data
ISR(uart3_write, UART3_T_TXE_vector) {
    // If TXE is set then we can sent more data
    if (UART3_SR & UART_SR_TXE) {
        // Do we have any more data to send ...
        if (read_buffer_position != write_buffer_position) {
            read_buffer_position++;
            if (read_buffer_position >= MAX_BUFFER_SIZE) {
                read_buffer_position = 0;
            }
            UART3_DR = buffer[read_buffer_position];
        } else {
            // If no more data to send then disable interrupts 
            CLRBIT(UART3_CR2, UART_CR2_TIEN);
        }
    }
}

/*
 * Display the character on the 7 segment display
 */
void show_letter(letter) {
    SET_PORT_PIN(GPIO_PORT_B, letters[letter]);
}

/*
 * For debugging
 */
void my_debug(char *function,int display_id) {
    sprintf(status,"Display ID: %d\nFunction: %s\nMessage Place: %d\nRead Place: %d\nWrite Place: %d\n",display_id,function,message_start_position, read_buffer_position,write_buffer_position);
}

/*
 * Main program loop
 */
void main(void) {
    unsigned char display_id;
    // Set frequency as 16 / 24 Mhz
    CLK_CKDIVR = 0x00;
    // Enable peripherals (i.e. UARTS)
    CLK_PCKENR1 = 0xFF;

    setup_gpio();
    setup_uarts();

    // Find which display we are showing and set the display to this
    display_id = GET_PORT_PIN(GPIO_PORT_D, 0x7);
    show_letter(display_id + 50);

    SETBIT(UART1_CR2, UART_CR2_RIEN);
    // Main loop
    for (;;) {
        my_debug("Main loop",display_id);
        // Put CPU into low power state until we get an interrupt
        // disable for debug 
        // wfi();
        // If we have received a complete message then try and display it
        if (message_received == 1) {
            strcpy(status,"Message recevied");
            // Reread the display ID in case it changed
            display_id = GET_PORT_PIN(GPIO_PORT_D, 0x7);
            // See if we have data for this display
            if (strlen(message)>display_id) {
                show_letter(message[display_id]);
            }
            message_received = 0;
        }
    }
}

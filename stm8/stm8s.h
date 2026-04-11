#define STM8S

// Some standard helper functions
#define ISR(name, vector) void name(void) __interrupt(vector - 2)
#define enableInterrupts() {__asm__("rim\n");}
#define wfi() {__asm__("wfi\n");}
#define CLRBIT(REG, VALUE) REG &= ~VALUE
#define SETBIT(REG, VALUE) REG |= VALUE
typedef unsigned char* 	gpio_port_t;
typedef unsigned char	gpio_pin_t;

// Memory mapped registers
// Clock dividor
#define CLK_CKDIVR *(volatile unsigned char *)0x50C6
// Preparable clock enable
#define CLK_PCKENR1 *(volatile unsigned char *)0x50c7

// Offsets for GPIO registers from the base
#define GPIO_OFST_ODR			0x0000
#define GPIO_OFST_IDR			0x0001
#define GPIO_OFST_DDR			0x0002
#define GPIO_OFST_CR1			0x0003
#define GPIO_OFST_CR2			0x0004

#define GPIO_PORT_A			(gpio_port_t)0x5000
#define GPIO_PORT_B			(gpio_port_t)0x5005
#define GPIO_PORT_C			(gpio_port_t)0x500A
#define GPIO_PORT_D			(gpio_port_t)0x500F

// Helper functions for reading and setting GPIO pins
#define GET_PORT_PIN(port, pin) (*(port + GPIO_OFST_IDR) & pin)
#define SET_PORT_PIN(port, pin) (*(port + GPIO_OFST_ODR) = pin)
#define SET_PORT_PIN_HIGH(port, pin) (*(port + GPIO_OFST_ODR) |= pin)
#define SET_PORT_PIN_LOW(port, pin) (*(port + GPIO_OFST_ODR) &= ~(pin))
// Helper fucntions to configure GPIO pins
// Input pin with interrupts disabled and pulled high
#define CONFIGURE_PORT_PIN_INPUT(port, pin) (*(port + GPIO_OFST_DDR) &= ~(pin)); (*(port + GPIO_OFST_CR1) |= pin); (*(port + GPIO_OFST_CR1) &= ~(pin));
// Output pins using push / pull and slow mode
#define CONFIGURE_PORT_PIN_OUTPUT(port, pin) (*(port + GPIO_OFST_DDR) |= pin); (*(port + GPIO_OFST_CR1) |= pin); (*(port + GPIO_OFST_CR2) &= ~(pin));



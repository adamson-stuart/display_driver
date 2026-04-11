// UART interrupt vectors
#define UART1_T_TXE_vector                   0x13
#define UART1_T_TC_vector                    0x13
#define UART1_R_OR_vector                    0x14
#define UART1_R_RXNE_vector                  0x14
#define UART1_R_IDLE_vector                  0x14
#define UART1_R_PE_vector                    0x14
#define UART1_R_LBDF_vector                  0x14
#define UART3_T_TXE_vector                   0x16
#define UART3_T_TC_vector                    0x16
#define UART3_R_OR_vector                    0x17
#define UART3_R_RXNE_vector                  0x17
#define UART3_R_IDLE_vector                  0x17
#define UART3_R_PE_vector                    0x17
#define UART3_R_LBDF_vector                  0x17


#define UART1_SR 		*(unsigned char*)0x5230
#define UART1_DR 		*(unsigned char*)0x5231
#define UART1_BRR1 	*(unsigned char*)0x5232
#define UART1_BRR2 	*(unsigned char*)0x5233
#define UART1_CR1 		*(unsigned char*)0x5234
#define UART1_CR2 		*(unsigned char*)0x5235
#define UART1_CR3		*(unsigned char*)0x5236
#define UART1_CR4		*(unsigned char*)0x5237
#define UART1_CR5		*(unsigned char*)0x5238
#define UART1_GTR		*(unsigned char*)0x5239
#define UART1_PSCR		*(unsigned char*)0x523A
#define UART3_SR 		*(unsigned char*)0x5240
#define UART3_DR 		*(unsigned char*)0x5241
#define UART3_BRR1 	*(unsigned char*)0x5242
#define UART3_BRR2 	*(unsigned char*)0x5243
#define UART3_CR1 		*(unsigned char*)0x5244
#define UART3_CR2 		*(unsigned char*)0x5245
#define UART3_CR3		*(unsigned char*)0x5246
#define UART3_CR4		*(unsigned char*)0x5247
#define UART3_CR5		*(unsigned char*)0x5248
#define UART3_GTR		*(unsigned char*)0x5249
#define UART3_PSCR		*(unsigned char*)0x524A

/* UART_CR1 bits */
#define UART_CR1_R8 	(1 << 7)
#define UART_CR1_T8 	(1 << 6)
#define UART_CR1_UARTD (1 << 5)
#define UART_CR1_M 	(1 << 4)
#define UART_CR1_WAKE 	(1 << 3)
#define UART_CR1_PCEN 	(1 << 2)
#define UART_CR1_PS 	(1 << 1)
#define UART_CR1_PIEN 	(1 << 0)

/* UART_CR2 bits */
#define UART_CR2_TIEN 	(1 << 7)
#define UART_CR2_TCIEN (1 << 6)
#define UART_CR2_RIEN 	(1 << 5)
#define UART_CR2_ILIEN (1 << 4)
#define UART_CR2_TEN 	(1 << 3)
#define UART_CR2_REN 	(1 << 2)
#define UART_CR2_RWU 	(1 << 1)
#define UART_CR2_SBK 	(1 << 0)

/* UART_CR3 bits */
#define UART_CR3_LINEN (1 << 6)
#define UART_CR3_STOP2 (1 << 5)
#define UART_CR3_STOP1 (1 << 4)
#define UART_CR3_CLKEN (1 << 3)
#define UART_CR3_CPOL 	(1 << 2)
#define UART_CR3_CPHA 	(1 << 1)
#define UART_CR3_LBCL 	(1 << 0)

/* UART_SR bits */
#define UART_SR_TXE 	(1 << 7)
#define UART_SR_TC 	(1 << 6)
#define UART_SR_RXNE 	(1 << 5)
#define UART_SR_IDLE 	(1 << 4)
#define UART_SR_OR 	(1 << 3)
#define UART_SR_NF 	(1 << 2)
#define UART_SR_FE 	(1 << 1)
#define UART_SR_PE 	(1 << 0)

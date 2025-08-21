#ifndef __BLT_USART_H
#define	__BLT_USART_H


#include "stm32f10x.h"
#include "main.h"

#define             BLT_USART_BAUD_RATE                       9600

#define             BLT_USARTx                                USART3
#define             BLT_USART_APBxClock_FUN                 RCC_APB1PeriphClockCmd
#define             BLT_USART_CLK                             RCC_APB1Periph_USART3
#define             BLT_USART_GPIO_APBxClock_FUN            RCC_APB2PeriphClockCmd
#define             BLT_USART_GPIO_CLK                       (RCC_APB2Periph_GPIOB )     
#define             BLT_USART_TX_PORT                         GPIOB   
#define             BLT_USART_TX_PIN                          GPIO_Pin_10
#define             BLT_USART_RX_PORT                         GPIOB 
#define             BLT_USART_RX_PIN                          GPIO_Pin_11
#define             BLT_USART_IRQ                             USART3_IRQn
#define             BLT_USART_IRQHandler                         USART3_IRQHandler
#define UART_BUFF_SIZE      1024
#define NumOfTask 3

void Blt_USART_Config(void);
void Blt_Init(void);
void Blt_Data(void);
static void NVIC_Configuration(void);
void BLT_USART_IRQHandler(void);

#endif /* __USART2_H */

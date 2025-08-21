#ifndef __HC595_H
#define	__HC595_H

#include "stm32f10x.h"

//LOAD
#define LOAD_GPIO_PORT    	GPIOB			              /* GPIO端口 */
#define LOAD_GPIO_CLK 	    RCC_APB2Periph_GPIOB		/* GPIO端口时钟 */
#define LOAD_GPIO_PIN		GPIO_Pin_7			        /* 连接到SCL时钟线的GPIO */

// CLK
#define CLK_GPIO_PORT    	GPIOB			              /* GPIO端口 */
#define CLK_GPIO_CLK 	    RCC_APB2Periph_GPIOB		/* GPIO端口时钟 */
#define CLK_GPIO_PIN		GPIO_Pin_8		       /* 连接到SCL时钟线的GPIO */

// SDK
#define SDK_GPIO_PORT    	GPIOB		               /* GPIO端口 */
#define SDK_GPIO_CLK 	    RCC_APB2Periph_GPIOB		/* GPIO端口时钟 */
#define SDK_GPIO_PIN		GPIO_Pin_9			        /* 连接到SCL时钟线的GPIO */

#define LOAD_ON digitalHi(LOAD_GPIO_PORT,LOAD_GPIO_PIN);
#define LOAD_OFF digitalLo(LOAD_GPIO_PORT,LOAD_GPIO_PIN);
#define CLK_ON digitalHi(CLK_GPIO_PORT,CLK_GPIO_PIN);
#define CLK_OFF digitalLo(CLK_GPIO_PORT,CLK_GPIO_PIN);
#define SDK_ON digitalHi(SDK_GPIO_PORT,SDK_GPIO_PIN);
#define SDK_OFF digitalLo(SDK_GPIO_PORT,SDK_GPIO_PIN);

/* 直接操作寄存器的方法控制IO */
#define	digitalHi(p,i)		 {p->BSRR=i;}	 //输出为高电平		
#define digitalLo(p,i)		 {p->BRR=i;}	 //输出低电平
#define digitalToggle(p,i) {p->ODR ^=i;} //输出反转状态

//void delay10ms(int);
void HC595_Init(void);
void HC595_Show(unsigned char);
void HC595_GPIO_Config(void);
#endif		

#ifndef __TIM_H__
#define __TIM_H__

#include "stm32f10x.h"
#include "main.h"

#define            LED_TIM_CH2_GPIO_CLK      RCC_APB2Periph_GPIOB
#define            LED_TIM_CH2_PORT          GPIOB
#define            LED_TIM_CH2_PIN           GPIO_Pin_7

#define            LED_TIM                   TIM4
#define            LED_TIM_APBxClock_FUN     RCC_APB1PeriphClockCmd
#define            LED_TIM_CLK               RCC_APB1Periph_TIM4
#define            LED_TIM_Period            10
#define            LED_TIM_Prescaler         71



void LED_Init(void);
void LED_TIM_Init(void);
static void LED_TIM_GPIO_Config(void);
static void LED_TIM_Mode_Config(void);
void LED_Ctrl(void);


#endif

/**
 * @file led_tim.c
 * @brief LED定时器控制模块
 * @details 实现LED的PWM调光控制，包括：
 * - LED PWM定时器初始化
 * - LED亮度调节
 * - LED状态控制
 * 
 * 依赖模块：
 * - main.h: 系统主头文件
 * - led_tim.h: LED定时器控制头文件
 */

#include "main.h"
#include "led_tim.h"

/**
 * @brief LED初始化函数
 * @details 初始化LED控制所需的：
 * 1. GPIO引脚配置
 * 2. 定时器PWM输出配置
 */
void LED_Init(void)
{
	LED_TIM_Init();
}
void LED_TIM_Init(void)
{
	LED_TIM_GPIO_Config();
	LED_TIM_Mode_Config();
}
void LED_Ctrl(void)
{
	if(catch==1)
	{
		TIM_SetCompare2(LED_TIM,9);
	}
	else if(catch==2)
	{
		TIM_SetCompare2(LED_TIM,2);
	}
}
static void LED_TIM_GPIO_Config(void) 
{
  GPIO_InitTypeDef GPIO_InitStructure;

	RCC_APB2PeriphClockCmd(LED_TIM_CH2_GPIO_CLK, ENABLE);
	
	LED_TIM_APBxClock_FUN(LED_TIM_CLK,ENABLE);
	//GPIO_PinRemapConfig(GPIO_PartialRemap_TIM3, ENABLE);
  GPIO_InitStructure.GPIO_Pin =  LED_TIM_CH2_PIN;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_Init(LED_TIM_CH2_PORT, &GPIO_InitStructure);
}

static void LED_TIM_Mode_Config(void)
{
	uint16_t CCR5_Val=5;
	
	TIM_OCInitTypeDef  TIM_OCInitStructure;
	
	TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;
	
	
	
	TIM_TimeBaseStructure.TIM_Period=LED_TIM_Period;		
	TIM_TimeBaseStructure.TIM_Prescaler= LED_TIM_Prescaler;	
	TIM_TimeBaseStructure.TIM_ClockDivision=TIM_CKD_DIV1;		
	TIM_TimeBaseStructure.TIM_CounterMode=TIM_CounterMode_Up;		
	TIM_TimeBaseStructure.TIM_RepetitionCounter=0;	
	TIM_TimeBaseInit(LED_TIM, &TIM_TimeBaseStructure);


	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;

	TIM_OCInitStructure.TIM_Pulse = CCR5_Val;
	TIM_OC2Init(LED_TIM, &TIM_OCInitStructure);
	TIM_OC2PreloadConfig(LED_TIM, TIM_OCPreload_Enable);
	
	TIM_Cmd(LED_TIM, ENABLE);
}


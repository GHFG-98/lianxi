/**
 * @file motor.c
 * @brief 电机控制模块
 * @details 实现四路PWM电机驱动控制，包括：
 * - 电机PWM输出初始化
 * - 电机速度控制
 * - 电机方向控制
 * 
 * 依赖模块：
 * - main.h: 系统主头文件
 * - motor.h: 电机控制头文件
 */
#include "moto.h"
#include "main.h"

/* 电机初始化函数
 * 功能：初始化电机控制所需的定时器
 */
void MOTO_Init(void)
{
	GENERAL_TIM_Init(); // 初始化通用定时器
}
/* 通用定时器初始化函数
 * 功能：配置定时器相关的GPIO和工作模式
 */
void GENERAL_TIM_Init(void)
{
	GENERAL_TIM_GPIO_Config(); // 配置定时器GPIO引脚
	GENERAL_TIM_Mode_Config(); // 配置定时器工作模式		
}
/* 定时器GPIO配置函数
 * 功能：配置定时器通道的GPIO引脚为复用推挽输出模式
 */
static void GENERAL_TIM_GPIO_Config(void) 
{ 
  GPIO_InitTypeDef GPIO_InitStructure;
	
	// 通道1 GPIO初始化
	GENERAL_TIM_APBxClock_FUN(GENERAL_TIM_CH1_GPIO_CLK, ENABLE); // 使能GPIO时钟
  GPIO_InitStructure.GPIO_Pin =  GENERAL_TIM_CH1_PIN; // 设置引脚
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP; // 复用推挽输出
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; // 输出速度50MHz
  GPIO_Init(GENERAL_TIM_CH1_PORT, &GPIO_InitStructure); // 初始化GPIO
	
	// ����Ƚ�ͨ��2 GPIO ��ʼ��
	GENERAL_TIM_APBxClock_FUN(GENERAL_TIM_CH2_GPIO_CLK, ENABLE);
  GPIO_InitStructure.GPIO_Pin =  GENERAL_TIM_CH2_PIN;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_Init(GENERAL_TIM_CH2_PORT, &GPIO_InitStructure);

	// ����Ƚ�ͨ��3 GPIO ��ʼ��
	GENERAL_TIM_APBxClock_FUN(GENERAL_TIM_CH3_GPIO_CLK, ENABLE);
  GPIO_InitStructure.GPIO_Pin =  GENERAL_TIM_CH3_PIN;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_Init(GENERAL_TIM_CH3_PORT, &GPIO_InitStructure);
	
	// ����Ƚ�ͨ��4 GPIO ��ʼ��
	GENERAL_TIM_APBxClock_FUN(GENERAL_TIM_CH4_GPIO_CLK, ENABLE);
  GPIO_InitStructure.GPIO_Pin =  GENERAL_TIM_CH4_PIN;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_Init(GENERAL_TIM_CH4_PORT, &GPIO_InitStructure);

}

/* 定时器工作模式配置函数
 * 功能：配置定时器基本参数和PWM输出模式
 */
static void GENERAL_TIM_Mode_Config(void)
{
	// PWM占空比初始值
	uint16_t CCR3_Val = 70; // 通道3初始占空比
	uint16_t CCR4_Val = 80; // 通道4初始占空比
	uint16_t CCR1_Val = 70; // 通道1初始占空比
	uint16_t CCR2_Val = 80; // 通道2初始占空比
	
	TIM_OCInitTypeDef  TIM_OCInitStructure; // 输出比较结构体
	TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure; // 时基结构体
	
	// 使能定时器时钟
	GENERAL_TIM_APBxClock_FUN( GENERAL_TIM_CLK ,ENABLE);

/*--------------------定时器时基结构体初始化-------------------------*/
	// 配置定时器基本工作参数
	
	// 设置自动重装载寄存器值，决定PWM周期
	// 计算公式：PWM频率 = 定时器时钟/((TIM_Prescaler+1)*(TIM_Period+1))
	TIM_TimeBaseStructure.TIM_Period=GENERAL_TIM_Period;	
	// 设置预分频值，决定计数频率
	// 计算公式：计数频率 = 定时器时钟/(TIM_Prescaler+1)
	TIM_TimeBaseStructure.TIM_Prescaler= GENERAL_TIM_Prescaler;	
	// 设置时钟分频因子，用于配置死区时间
	// TIM_CKD_DIV1表示不分频
	TIM_TimeBaseStructure.TIM_ClockDivision=TIM_CKD_DIV1;		
	// 设置计数器计数模式
	// TIM_CounterMode_Up表示向上计数模式
	TIM_TimeBaseStructure.TIM_CounterMode=TIM_CounterMode_Up;		
	// 设置重复计数器的值（高级定时器才有此功能）
	TIM_TimeBaseStructure.TIM_RepetitionCounter=0;	
	// 初始化定时器时基单元
	TIM_TimeBaseInit(GENERAL_TIM, &TIM_TimeBaseStructure);

	/*--------------------输出比较结构体初始化-------------------*/	

	// 配置为PWM模式1
	// 在PWM模式1下，当计数器值小于比较值时输出有效电平
	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;
	// 使能输出比较功能
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
	// 设置输出极性为高电平有效
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;
	// 配置通道1 PWM参数
	// TIM_Pulse设置比较值，决定PWM占空比
	TIM_OCInitStructure.TIM_Pulse = CCR1_Val;
	// 初始化通道1输出比较功能
	TIM_OC1Init(GENERAL_TIM, &TIM_OCInitStructure);
	// 使能通道1预装载寄存器
	TIM_OC1PreloadConfig(GENERAL_TIM, TIM_OCPreload_Enable);
	
	// 配置通道2 PWM参数
	TIM_OCInitStructure.TIM_Pulse = CCR2_Val;
	TIM_OC2Init(GENERAL_TIM, &TIM_OCInitStructure);
	TIM_OC2PreloadConfig(GENERAL_TIM, TIM_OCPreload_Enable);
	
	// 配置通道3 PWM参数
	TIM_OCInitStructure.TIM_Pulse = CCR3_Val;
	TIM_OC3Init(GENERAL_TIM, &TIM_OCInitStructure);
	TIM_OC3PreloadConfig(GENERAL_TIM, TIM_OCPreload_Enable);
	
	// 配置通道4 PWM参数
	TIM_OCInitStructure.TIM_Pulse = CCR4_Val;
	TIM_OC4Init(GENERAL_TIM, &TIM_OCInitStructure);
	TIM_OC4PreloadConfig(GENERAL_TIM, TIM_OCPreload_Enable);
	
	// 使能定时器
	TIM_Cmd(GENERAL_TIM, ENABLE);
	// 高级定时器需要额外使能PWM输出（此定时器为通用定时器，故注释掉）
	//TIM_CtrlPWMOutputs(TIM8, ENABLE);
}


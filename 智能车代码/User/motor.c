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

#include "motor.h"
#include "main.h"

/**
 * @brief 电机初始化函数
 * @details 初始化电机控制所需的：
 * 1. GPIO引脚配置
 * 2. 定时器PWM输出配置
 */
void MOTO_Init(void)
{
	GENERAL_TIM_Init();
}
//void GENERAL_TIM_Init(void)
//{
//	GENERAL_TIM_GPIO_Config();
//	GENERAL_TIM_Mode_Config();		
//}
//static void GENERAL_TIM_GPIO_Config(void) 
//{ 
//  GPIO_InitTypeDef GPIO_InitStructure;
//	
//	// ����Ƚ�ͨ��1 GPIO ��ʼ��
//	GENERAL_TIM_APBxClock_FUN(GENERAL_TIM_CH1_GPIO_CLK, ENABLE);
//  GPIO_InitStructure.GPIO_Pin =  GENERAL_TIM_CH1_PIN;
//  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
//  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
//  GPIO_Init(GENERAL_TIM_CH1_PORT, &GPIO_InitStructure);
//	
//	// ����Ƚ�ͨ��2 GPIO ��ʼ��
//	GENERAL_TIM_APBxClock_FUN(GENERAL_TIM_CH2_GPIO_CLK, ENABLE);
//  GPIO_InitStructure.GPIO_Pin =  GENERAL_TIM_CH2_PIN;
//  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
//  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
//  GPIO_Init(GENERAL_TIM_CH2_PORT, &GPIO_InitStructure);

//	// ����Ƚ�ͨ��3 GPIO ��ʼ��
//	GENERAL_TIM_APBxClock_FUN(GENERAL_TIM_CH3_GPIO_CLK, ENABLE);
//  GPIO_InitStructure.GPIO_Pin =  GENERAL_TIM_CH3_PIN;
//  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
//  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
//  GPIO_Init(GENERAL_TIM_CH3_PORT, &GPIO_InitStructure);
//	
////	// ����Ƚ�ͨ��4 GPIO ��ʼ��
////	GENERAL_TIM_APBxClock_FUN(RCC_APB2Periph_GPIOB|RCC_APB2Periph_AFIO, ENABLE);
////	GENERAL_TIM_APBxClock_FUN(RCC_APB1Periph_TIM3 ,ENABLE);
////	GPIO_PinRemapConfig(GPIO_PartialRemap_TIM3, ENABLE);
////  GPIO_InitStructure.GPIO_Pin =  GPIO_Pin_5;
////  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
////  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
////  GPIO_Init(GPIOB, &GPIO_InitStructure);

//}

//static void GENERAL_TIM_Mode_Config(void)
//{
//	
//		uint16_t CCR3_Val = 8;
//		//uint16_t CCR6_Val = 0;
//	  uint16_t CCR1_Val = 8;
//		uint16_t CCR2_Val = 8;
//		TIM_OCInitTypeDef  TIM_OCInitStructure;//��ʱ��ģʽ�ṹ��
//	
//	  TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;//ʱ���ṹ��
//  // ������ʱ��ʱ��,���ڲ�ʱ��CK_INT=72M
//	GENERAL_TIM_APBxClock_FUN( GENERAL_TIM_CLK ,ENABLE);
//	

///*--------------------ʱ���ṹ���ʼ��-------------------------*/
//	// �������ڣ���������Ϊ100K
//	

//	// �Զ���װ�ؼĴ�����ֵ���ۼ�TIM_Period+1��Ƶ�ʺ����һ�����»����ж�
//	TIM_TimeBaseStructure.TIM_Period=GENERAL_TIM_Period;	
//	// ����CNT��������ʱ�� = Fck_int/(psc+1)
//	TIM_TimeBaseStructure.TIM_Prescaler= GENERAL_TIM_Prescaler;	
//	// ʱ�ӷ�Ƶ���� ����������ʱ��ʱ��Ҫ�õ�
//	TIM_TimeBaseStructure.TIM_ClockDivision=TIM_CKD_DIV1;		
//	// ����������ģʽ������Ϊ���ϼ���
//	TIM_TimeBaseStructure.TIM_CounterMode=TIM_CounterMode_Up;		
//	// �ظ���������ֵ��û�õ����ù�
//	TIM_TimeBaseStructure.TIM_RepetitionCounter=0;	
//	// ��ʼ����ʱ��
//	TIM_TimeBaseInit(GENERAL_TIM, &TIM_TimeBaseStructure);
//	
////	GENERAL_TIM_APBxClock_FUN(RCC_APB1Periph_TIM3 ,ENABLE);
////	// �Զ���װ�ؼĴ�����ֵ���ۼ�TIM_Period+1��Ƶ�ʺ����һ�����»����ж�
////	TIM_TimeBaseStructure.TIM_Period=GENERAL_TIM_Period;	
////	// ����CNT��������ʱ�� = Fck_int/(psc+1)
////	TIM_TimeBaseStructure.TIM_Prescaler= GENERAL_TIM_Prescaler;	
////	// ʱ�ӷ�Ƶ���� ����������ʱ��ʱ��Ҫ�õ�
////	TIM_TimeBaseStructure.TIM_ClockDivision=TIM_CKD_DIV1;		
////	// ����������ģʽ������Ϊ���ϼ���
////	TIM_TimeBaseStructure.TIM_CounterMode=TIM_CounterMode_Up;		
////	// �ظ���������ֵ��û�õ����ù�
////	TIM_TimeBaseStructure.TIM_RepetitionCounter=0;	
////	
////	TIM_TimeBaseInit(TIM3, &TIM_TimeBaseStructure);

//	/*--------------------����ȽϽṹ���ʼ��-------------------*/	

//	// ����ΪPWMģʽ1
//	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;
//	// ���ʹ��
//	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
//	// ���ͨ����ƽ��������	
//	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;
//	
//	// ����Ƚ�ͨ�� 1
//	TIM_OCInitStructure.TIM_Pulse = CCR1_Val;
//	TIM_OC1Init(GENERAL_TIM, &TIM_OCInitStructure);
//	TIM_OC1PreloadConfig(GENERAL_TIM, TIM_OCPreload_Enable);
//	// ����Ƚ�ͨ�� 2
//	TIM_OCInitStructure.TIM_Pulse = CCR2_Val;
//	TIM_OC2Init(GENERAL_TIM, &TIM_OCInitStructure);
//	TIM_OC2PreloadConfig(GENERAL_TIM, TIM_OCPreload_Enable);
//	// ����Ƚ�ͨ�� 3
//	TIM_OCInitStructure.TIM_Pulse = CCR3_Val;
//	TIM_OC3Init(GENERAL_TIM, &TIM_OCInitStructure);
//	TIM_OC3PreloadConfig(GENERAL_TIM, TIM_OCPreload_Enable);
//	
//	
//	TIM_Cmd(GENERAL_TIM, ENABLE);
//	//TIM_CtrlPWMOutputs(TIM3, ENABLE);

//	T_TIM_GPIO_Config();
//	T_TIM_Mode_Config();
////	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;
////	// ���ʹ��
////	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
////	// ���ͨ����ƽ��������	
////	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;
////	// ����Ƚ�ͨ�� 4
////	TIM_OCInitStructure.TIM_Pulse = CCR6_Val;
////	TIM_OC2Init(TIM3, &TIM_OCInitStructure);
////	TIM_OC2PreloadConfig(TIM3, TIM_OCPreload_Enable);
////	
////	// ʹ�ܼ�����
////	
////	TIM_Cmd(TIM3, ENABLE);
////	//�����ʹ��  ͨ�ö�ʱ������Ҫ��һ��
////	//TIM_CtrlPWMOutputs(TIM3, ENABLE);
//}
//static void T_TIM_GPIO_Config(void) 
//{
//  GPIO_InitTypeDef GPIO_InitStructure;

//	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB|RCC_APB2Periph_AFIO, ENABLE);
//	
//	LED_TIM_APBxClock_FUN(RCC_APB1Periph_TIM3,ENABLE);
//	GPIO_PinRemapConfig(GPIO_PartialRemap_TIM3, ENABLE);
//  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5;
//  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
//  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
//  GPIO_Init(GPIOB, &GPIO_InitStructure);
//}

//static void T_TIM_Mode_Config(void)
//{
//	uint16_t CCR6_Val=9;
//	
//	TIM_OCInitTypeDef  TIM_OCInitStructure;
//	
//	TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;
//	
//	
//	
//	TIM_TimeBaseStructure.TIM_Period=10;		
//	TIM_TimeBaseStructure.TIM_Prescaler= 71;	
//	TIM_TimeBaseStructure.TIM_ClockDivision=TIM_CKD_DIV1;		
//	TIM_TimeBaseStructure.TIM_CounterMode=TIM_CounterMode_Up;		
//	TIM_TimeBaseStructure.TIM_RepetitionCounter=0;	
//	TIM_TimeBaseInit(TIM3, &TIM_TimeBaseStructure);


//	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;
//	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
//	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;

//	TIM_OCInitStructure.TIM_Pulse = CCR6_Val;
//	TIM_OC2Init(TIM3, &TIM_OCInitStructure);
//	TIM_OC2PreloadConfig(TIM3, TIM_OCPreload_Enable);
//	
//	TIM_Cmd(TIM3, ENABLE);
//}

#include "motor.h"
#include "main.h"

void MOTO_Init(void)
{
	GENERAL_TIM_Init();
}
void GENERAL_TIM_Init(void)
{
	GENERAL_TIM_GPIO_Config();
	GENERAL_TIM_Mode_Config();		
}
static void GENERAL_TIM_GPIO_Config(void) 
{ 
  GPIO_InitTypeDef GPIO_InitStructure;
	
	// ??????1 GPIO ???
	RCC_APB2PeriphClockCmd(GENERAL_TIM_CH1_GPIO_CLK, ENABLE);
  GPIO_InitStructure.GPIO_Pin =  GENERAL_TIM_CH1_PIN;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_Init(GENERAL_TIM_CH1_PORT, &GPIO_InitStructure);
	
	// ??????2 GPIO ???
	RCC_APB2PeriphClockCmd(GENERAL_TIM_CH2_GPIO_CLK, ENABLE);
  GPIO_InitStructure.GPIO_Pin =  GENERAL_TIM_CH2_PIN;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_Init(GENERAL_TIM_CH2_PORT, &GPIO_InitStructure);

	// ??????3 GPIO ???
	RCC_APB2PeriphClockCmd(GENERAL_TIM_CH3_GPIO_CLK, ENABLE);
  GPIO_InitStructure.GPIO_Pin =  GENERAL_TIM_CH3_PIN;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_Init(GENERAL_TIM_CH3_PORT, &GPIO_InitStructure);
	
	// ??????4 GPIO ???
	RCC_APB2PeriphClockCmd(GENERAL_TIM_CH4_GPIO_CLK, ENABLE);
  GPIO_InitStructure.GPIO_Pin =  GENERAL_TIM_CH4_PIN;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_Init(GENERAL_TIM_CH4_PORT, &GPIO_InitStructure);

}

static void GENERAL_TIM_Mode_Config(void)
{
		uint16_t CCR1_Val = 0;
		uint16_t CCR2_Val = 0;
		uint16_t CCR3_Val = 0;
		uint16_t CCR4_Val = 0;
	  
		TIM_OCInitTypeDef  TIM_OCInitStructure;//????????
	
	  TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;//?????
  // ???????,?????CK_INT=72M
	GENERAL_TIM_APBxClock_FUN( GENERAL_TIM_CLK ,ENABLE);

/*--------------------????????-------------------------*/
	// ????,?????100K
	

	// ??????????,??TIM_Period+1??????????????
	TIM_TimeBaseStructure.TIM_Period=GENERAL_TIM_Period;	
	// ??CNT?????? = Fck_int/(psc+1)
	TIM_TimeBaseStructure.TIM_Prescaler= GENERAL_TIM_Prescaler;	
	// ?????? ,???????????
	TIM_TimeBaseStructure.TIM_ClockDivision=TIM_CKD_DIV1;		
	// ???????,???????
	TIM_TimeBaseStructure.TIM_CounterMode=TIM_CounterMode_Up;		
	// ???????,??????
	TIM_TimeBaseStructure.TIM_RepetitionCounter=0;	
	// ??????
	TIM_TimeBaseInit(GENERAL_TIM, &TIM_TimeBaseStructure);

	/*--------------------??????????-------------------*/	

	// ???PWM??1
	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;
	// ????
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
	// ??????????	
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;
	// ?????? 1
	TIM_OCInitStructure.TIM_Pulse = CCR1_Val;
	TIM_OC1Init(GENERAL_TIM, &TIM_OCInitStructure);
	TIM_OC1PreloadConfig(GENERAL_TIM, TIM_OCPreload_Enable);
	
	// ?????? 2
	TIM_OCInitStructure.TIM_Pulse = CCR2_Val;
	TIM_OC2Init(GENERAL_TIM, &TIM_OCInitStructure);
	TIM_OC2PreloadConfig(GENERAL_TIM, TIM_OCPreload_Enable);
	// ?????? 3
	TIM_OCInitStructure.TIM_Pulse = CCR3_Val;
	TIM_OC3Init(GENERAL_TIM, &TIM_OCInitStructure);
	TIM_OC3PreloadConfig(GENERAL_TIM, TIM_OCPreload_Enable);
	
	// ?????? 4
	TIM_OCInitStructure.TIM_Pulse = CCR4_Val;
	TIM_OC4Init(GENERAL_TIM, &TIM_OCInitStructure);
	TIM_OC4PreloadConfig(GENERAL_TIM, TIM_OCPreload_Enable);
	
	// ?????
	TIM_Cmd(GENERAL_TIM, ENABLE);
	//?????  ???????????
	//TIM_CtrlPWMOutputs(TIM8, ENABLE);
}

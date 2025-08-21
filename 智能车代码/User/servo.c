//#include "main.h"
//#include "servo.h"
//#include "systick.h"

//uint16_t angle;
//void Servo_TIM_Init(void)
//{
//	Servo_TIM_GPIO_Config();
//	Servo_TIM_Mode_Config();
//	angle=90;
//	Servo_ON();
//	Delay_ms(150);
//	if(catch==2)
//  {      
//		for(angle=90;angle>=64;angle-=2)
//		//for(angle=11;angle>=5;angle-=1)
//		{
//			//TIM_SetCompare1(SERVO_TIM,angle);
//			Servo_ON();
//			Delay_ms(2);
//		}
//  }
//	else if(catch==1)
//	{      
//		Servo_OFF();
//		Delay_ms(150);
//  }	
//	else
//	{
//	}
//}
//void Servo_TIM_GPIO_Config()
//{
//	GPIO_InitTypeDef GPIO_InitStructure;
//	RCC_APB2PeriphClockCmd(SERVO_TIM_GPIO_CLK, ENABLE);
//  GPIO_InitStructure.GPIO_Pin =  SERVO_TIM_PIN;
//  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
//  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
//  GPIO_Init(SERVO_TIM_PORT, &GPIO_InitStructure);
//}
//void Servo_TIM_Mode_Config()
//{
//	SERVO_TIM_APBxClock_FUN(SERVO_TIM_CLK,ENABLE);
//	TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;
//	TIM_TimeBaseStructure.TIM_Period=SERVO_TIM_Period;
//	TIM_TimeBaseStructure.TIM_Prescaler= SERVO_TIM_Prescaler;	
//	TIM_TimeBaseStructure.TIM_ClockDivision=TIM_CKD_DIV1;	
//	TIM_TimeBaseStructure.TIM_CounterMode=TIM_CounterMode_Up;	
//	TIM_TimeBaseStructure.TIM_RepetitionCounter=0;	
//	TIM_TimeBaseInit(SERVO_TIM, &TIM_TimeBaseStructure);
//	TIM_Cmd(SERVO_TIM, ENABLE);
//}
//void Servo_ON()
//{
//	
//	
//	TIM_OCInitTypeDef  TIM_OCInitStructure;
//	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;
//	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
//	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;
//	
//	TIM_OCInitStructure.TIM_Pulse = angle;
//	TIM_OC1Init(SERVO_TIM, &TIM_OCInitStructure);
//	TIM_OC1PreloadConfig(SERVO_TIM, TIM_OCPreload_Enable);
//}
//void Servo_OFF()
//{
//	angle = 90;					
//	TIM_OCInitTypeDef  TIM_OCInitStructure;
//	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;
//	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
//	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;
//	
//	TIM_OCInitStructure.TIM_Pulse = angle;
//	TIM_OC1Init(SERVO_TIM, &TIM_OCInitStructure);
//	TIM_OC1PreloadConfig(SERVO_TIM, TIM_OCPreload_Enable);
//}
#include "main.h"
#include "servo.h"
#include "systick.h"

/* 伺服电机角度变量 */
uint16_t angle1;  // 伺服电机1当前角度
uint16_t angle2;  // 伺服电机2当前角度

/* 伺服电机初始化函数
 * 功能：初始化伺服电机控制所需的定时器和GPIO
 */
void Servo_TIM_Init(void)
{
	SERVO_TIM_GPIO_Config();  // 配置定时器GPIO引脚
	SERVO_TIM_Mode_Config();   // 配置定时器工作模式
	Servo1_Ctrl();            // 控制伺服电机1
	Servo2_Ctrl();            // 控制伺服电机2
}
/* 伺服电机1控制函数
 * 功能：控制伺服电机1从90度缓慢转动到56度
 */
void Servo1_Ctrl(void)
{
	TIM_SetCompare1(SERVO_TIM,90);  // 初始设置为90度
	Delay_ms(200);                  // 延时200ms
	for(angle1=90;angle1>=56;angle1-=1)  // 从90度逐步减小到56度
		{
			TIM_SetCompare1(SERVO_TIM,angle1);  // 设置PWM占空比控制角度
			Delay_ms(5);                       // 每步延时5ms实现平滑转动
		}
}
/* 伺服电机2控制函数
 * 功能：控制伺服电机2在60度和110度之间来回摆动
 */
void Servo2_Ctrl(void)
{
	TIM_SetCompare2(SERVO_TIM,60);  // 初始设置为60度
	Delay_ms(500);                   // 延时500ms
	for(angle2=60;angle2<=110;angle2+=1)  // 从60度逐步增加到110度
		{
			TIM_SetCompare2(SERVO_TIM,angle2);  // 设置PWM占空比控制角度
			Delay_ms(5);                        // 每步延时5ms实现平滑转动
		}
		Delay_ms(500);  // 在110度位置停留500ms
	for(angle2=110;angle2<=60;angle2-=1)  // 从110度逐步减小到60度
		{
			TIM_SetCompare2(SERVO_TIM,angle2);  // 设置PWM占空比控制角度
			Delay_ms(5);                        // 每步延时5ms实现平滑转动
		}
}
/* 伺服电机定时器GPIO配置函数
 * 功能：配置伺服电机控制所需的GPIO引脚
 * 1. 使能GPIO时钟
 * 2. 配置GPIO引脚为复用推挽输出模式
 * 3. 设置引脚输出速度
 */
static void SERVO_TIM_GPIO_Config(void) 
{ 
  GPIO_InitTypeDef GPIO_InitStructure;
	
	// 配置伺服电机1的GPIO引脚
	RCC_APB2PeriphClockCmd(SERVO_TIM_GPIO_CLK, ENABLE);  // 使能GPIO时钟
  GPIO_InitStructure.GPIO_Pin =  SERVO_TIM_CH1_PIN;  // 选择要控制的GPIO引脚
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;    // 设置引脚模式为复用推挽输出
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;  // 设置引脚速度为50MHz
  GPIO_Init(SERVO_TIM_PORT, &GPIO_InitStructure);    // 调用库函数，初始化GPIO
	
	// 配置伺服电机2的GPIO引脚
	RCC_APB2PeriphClockCmd(SERVO_TIM_GPIO_CLK, ENABLE);  // 使能GPIO时钟
  GPIO_InitStructure.GPIO_Pin =  SERVO_TIM_CH2_PIN;  // 选择要控制的GPIO引脚
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;    // 设置引脚模式为复用推挽输出
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;  // 设置引脚速度为50MHz
  GPIO_Init(SERVO_TIM_PORT, &GPIO_InitStructure);    // 调用库函数，初始化GPIO

}

/* 伺服电机定时器工作模式配置函数
 * 功能：配置定时器的工作模式，包括：
 * 1. 时基单元配置：配置定时器的计数周期、预分频值等
 * 2. 输出比较单元配置：配置PWM模式、输出状态、极性等
 * 3. 使能定时器工作
 */
static void SERVO_TIM_Mode_Config(void)
{
	// 定义输出比较结构体
	TIM_OCInitTypeDef  TIM_OCInitStructure;
	// 定义时基结构体
	TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;

	// 使能定时器时钟，内部时钟CK_INT=72M
	SERVO_TIM_APBxClock_FUN(SERVO_TIM_CLK, ENABLE);

	/*--------------------时基单元配置-------------------------*/
	// 配置定时器基本工作参数
	// 自动重装载值，决定PWM周期
	TIM_TimeBaseStructure.TIM_Period = SERVO_TIM_Period;
	// 预分频值，决定计数频率
	TIM_TimeBaseStructure.TIM_Prescaler = SERVO_TIM_Prescaler;
	// 时钟分频因子，配置死区时间时需要用到
	TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;
	// 计数器计数模式，设置为向上计数
	TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
	// 重复计数器的值，高级定时器才有
	TIM_TimeBaseStructure.TIM_RepetitionCounter = 0;
	// 初始化定时器
	TIM_TimeBaseInit(SERVO_TIM, &TIM_TimeBaseStructure);

	/*--------------------输出比较单元配置-------------------*/
	// 配置为PWM模式1
	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;
	// 使能输出比较功能
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
	// 设置输出极性为高电平有效
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;

	// 配置通道1
	TIM_OCInitStructure.TIM_Pulse = 0;  // 设置初始占空比为0
	TIM_OC1Init(SERVO_TIM, &TIM_OCInitStructure);
	TIM_OC1PreloadConfig(SERVO_TIM, TIM_OCPreload_Enable);  // 使能预装载
	
	// 配置通道2
	TIM_OCInitStructure.TIM_Pulse = 0;  // 设置初始占空比为0
	TIM_OC2Init(SERVO_TIM, &TIM_OCInitStructure);
	TIM_OC2PreloadConfig(SERVO_TIM, TIM_OCPreload_Enable);  // 使能预装载
	
	// 使能定时器
	TIM_Cmd(SERVO_TIM, ENABLE);
}

#include "stm32f10x.h"
#include "main.h"

/**
 * @file main.c
 * @brief 智能车主控制程序
 * @details 主要功能模块包括:
 * - 蓝牙通信模块(blt_usart.c): 负责与手机APP通信，接收控制指令
 * - 电机驱动模块(motor.c): 控制四个电机的PWM输出，实现运动控制
 * - LED控制模块(led_tim.c): 通过PWM控制LED亮度
 * - 循迹模块(track.c): 通过四路循迹传感器检测黑线，实现自动寻迹功能
 * - 蓝牙协议处理模块(718blt.c): 解析蓝牙指令，处理各种控制事件
 */

/**
  * @brief  全局变量定义
  */
uint16_t catch=2;  // LED控制标志位，用于控制LED的PWM占空比
uint8_t speed;     // 蓝牙控制的速度值
uint8_t turn;      // 蓝牙控制的转向值

/**
  * @brief  主函数
  * @note   系统的主要功能模块包括：
  *         1. 蓝牙通信模块(blt_usart.c)：负责与手机APP通信，接收控制指令
  *         2. 电机驱动模块(motor.c)：控制四个电机的PWM输出，实现运动控制
  *         3. LED控制模块(led_tim.c)：通过PWM控制LED亮度
  *         4. 循迹模块(track.c)：通过四路循迹传感器检测黑线，实现自动寻迹功能
  *         5. 蓝牙协议处理模块(718blt.c)：解析蓝牙指令，处理各种控制事件
  */
int main(void)
{
	/* 初始化蓝牙通信模块 */
	Blt_Init();      // 该函数定义于blt_usart.c，会同时初始化电机和LED
	Blt_Data();      // 该函数定义于blt_usart.c，进入蓝牙数据处理循环

	/* 以下为其他可选功能，根据需要取消注释 */
	//Track_Init();  // 初始化循迹功能
	//xunji();       // 启动循迹功能
	//LED_Init();    // 单独初始化LED（如果不使用蓝牙控制时）
	//LED_Ctrl();    // LED控制函数
	//Servo_TIM_Init(); // 舵机初始化（如果使用舵机）
	
	return 0;
}
/*********************************************END OF FILE**********************/

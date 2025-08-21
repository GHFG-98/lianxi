// 伺服电机控制头文件
// 包含伺服电机控制所需的宏定义和函数声明

#ifndef __SERVO_H
#define __SERVO_H

#include "stm32f10x.h"  // STM32F10x库头文件
#include "main.h"       // 主程序头文件

// 定义伺服电机定时器相关的GPIO时钟、端口和引脚
#define SERVO_TIM_GPIO_CLK RCC_APB2Periph_GPIOB
#define SERVO_TIM_PORT GPIOB
#define SERVO_TIM_CH1_PIN GPIO_Pin_6
#define SERVO_TIM_CH2_PIN GPIO_Pin_7

// 定义伺服电机定时器相关参数
#define SERVO_TIM TIM4
#define SERVO_TIM_APBxClock_FUN RCC_APB1PeriphClockCmd
#define SERVO_TIM_CLK RCC_APB1Periph_TIM4
#define SERVO_TIM_Period 1799  // 定时器周期
#define SERVO_TIM_Prescaler 799  // 定时器预分频值

// 函数声明
void Servo_TIM_Init(void);  // 初始化伺服电机定时器
void Servo1_Ctrl(void);     // 控制伺服电机1
void Servo2_Ctrl(void);     // 控制伺服电机2
static void SERVO_TIM_GPIO_Config(void);  // 配置伺服电机定时器GPIO
static void SERVO_TIM_Mode_Config(void);  // 配置伺服电机定时器工作模式

#endif

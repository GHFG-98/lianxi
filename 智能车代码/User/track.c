/**
 * @file track.c
 * @brief 循迹控制模块
 * @details 实现智能车循迹功能，包括：
 * - 循迹传感器GPIO初始化
 * - 循迹传感器数据采集
 * - 根据传感器数据控制电机转向
 * 
 * 依赖模块：
 * - stm32f10x.h: STM32标准外设库
 * - track.h: 循迹模块头文件
 * - motor.h: 电机控制模块
 */

#include "stm32f10x.h" // 引入STM32F10x系列的主头文件，包含寄存器定义和外设驱动
#include "track.h"      // 引入本模块的头文件，声明相关函数和宏
#include "motor.h"      // 引入电机控制相关头文件

int n; // 定义全局变量n，用于存储PWM占空比或速度值

int Track_Init(void)
{ 
	TRACK_GPIO_Config(); // 初始化循迹传感器相关GPIO
	MOTO_Init();         // 初始化电机控制相关硬件
	while(1)
	{ 	
// 如果四路循迹传感器全为低电平，表示全部压线，车辆直行
if(GPIO_ReadInputDataBit(TRACK1_PORT,  TRACK1_PIN)==RESET&&GPIO_ReadInputDataBit(TRACK2_PORT,  TRACK2_PIN)==RESET&&GPIO_ReadInputDataBit(TRACK3_PORT,  TRACK3_PIN)==RESET&&GPIO_ReadInputDataBit(TRACK4_PORT,  TRACK4_PIN)==RESET)
   {n=100; // 设置PWM占空比为100
	 TIM_SetCompare1(GENERAL_TIM,n);TIM_SetCompare2(GENERAL_TIM,n);TIM_SetCompare3(GENERAL_TIM,n);TIM_SetCompare4(GENERAL_TIM,n); // 四路电机全速前进
	 }
// 只有第1路为高电平，其余为低，车辆偏左，需右转修正
   if(GPIO_ReadInputDataBit(TRACK1_PORT,  TRACK1_PIN)==SET&&GPIO_ReadInputDataBit(TRACK2_PORT,  TRACK2_PIN)==RESET&&GPIO_ReadInputDataBit(TRACK3_PORT,  TRACK3_PIN)==RESET&&GPIO_ReadInputDataBit(TRACK4_PORT,  TRACK4_PIN)==RESET)
   {
	 TIM_SetCompare1(GENERAL_TIM,20);TIM_SetCompare2(GENERAL_TIM,40);TIM_SetCompare3(GENERAL_TIM,60);TIM_SetCompare4(GENERAL_TIM,80); // 逐步调整PWM，实现右转
	 }
// 只有第2路为高电平，其余为低，车辆略偏左，需小幅右转
   if(GPIO_ReadInputDataBit(TRACK1_PORT,  TRACK1_PIN)==RESET&&GPIO_ReadInputDataBit(TRACK2_PORT,  TRACK2_PIN)==SET&&GPIO_ReadInputDataBit(TRACK3_PORT,  TRACK3_PIN)==RESET&&GPIO_ReadInputDataBit(TRACK4_PORT,  TRACK4_PIN)==RESET)
   {
	 TIM_SetCompare1(GENERAL_TIM,30);TIM_SetCompare2(GENERAL_TIM,40);TIM_SetCompare3(GENERAL_TIM,50);TIM_SetCompare4(GENERAL_TIM,60); // 右转幅度较小
	 }  
// 只有第3路为高电平，其余为低，车辆略偏右，需小幅左转
	 if(GPIO_ReadInputDataBit(TRACK1_PORT,  TRACK1_PIN)==RESET&&GPIO_ReadInputDataBit(TRACK2_PORT,  TRACK2_PIN)==RESET&&GPIO_ReadInputDataBit(TRACK3_PORT,  TRACK3_PIN)==SET&&GPIO_ReadInputDataBit(TRACK4_PORT,  TRACK4_PIN)==RESET)
   {
	 TIM_SetCompare1(GENERAL_TIM,50);TIM_SetCompare2(GENERAL_TIM,40);TIM_SetCompare3(GENERAL_TIM,30);TIM_SetCompare4(GENERAL_TIM,40); // 左转幅度较小
	 }
// 只有第4路为高电平，其余为低，车辆偏右，需左转修正
	 if(GPIO_ReadInputDataBit(TRACK1_PORT,  TRACK1_PIN)==RESET&&GPIO_ReadInputDataBit(TRACK2_PORT,  TRACK2_PIN)==RESET&&GPIO_ReadInputDataBit(TRACK3_PORT,  TRACK3_PIN)==RESET&&GPIO_ReadInputDataBit(TRACK4_PORT,  TRACK4_PIN)==SET)
   {
	 TIM_SetCompare1(GENERAL_TIM,60);TIM_SetCompare2(GENERAL_TIM,80);TIM_SetCompare3(GENERAL_TIM,20);TIM_SetCompare4(GENERAL_TIM,40); // 逐步调整PWM，实现左转
	 }
// 四路传感器全为高电平，车辆完全偏离赛道，停车
	 if(GPIO_ReadInputDataBit(TRACK1_PORT,  TRACK1_PIN)==SET&&GPIO_ReadInputDataBit(TRACK2_PORT,  TRACK2_PIN)==SET&&GPIO_ReadInputDataBit(TRACK3_PORT,  TRACK3_PIN)==SET&&GPIO_ReadInputDataBit(TRACK4_PORT,  TRACK4_PIN)==SET)
   {n=0; // 停止
	 TIM_SetCompare1(GENERAL_TIM,n);TIM_SetCompare2(GENERAL_TIM,n);TIM_SetCompare3(GENERAL_TIM,n);TIM_SetCompare4(GENERAL_TIM,n);
	}
}
} 	

void TRACK_GPIO_Config(void)
{
  GPIO_InitTypeDef GPIO; // 定义GPIO初始化结构体
	TRACK1_APBxClock_FUN  ( TRACK1_GPIO_CLK  ,ENABLE ); // 使能TRACK1对应GPIO时钟
	GPIO.GPIO_Pin= TRACK1_PIN ; // 设置TRACK1引脚
	GPIO.GPIO_Mode=GPIO_Mode_IN_FLOATING; // 设置为浮空输入模式
	//GPIO.GPIO_Speed = GPIO_Speed_50MHz; // 可选，输入模式下速度无关
	GPIO_Init(TRACK1_PORT, &GPIO); // 初始化TRACK1端口
	GPIO_ResetBits(TRACK1_PORT,TRACK1_PIN); // 复位TRACK1引脚
	
	
	
	
	TRACK2_APBxClock_FUN( TRACK2_GPIO_CLK ,ENABLE ); // 使能TRACK2对应GPIO时钟
	GPIO.GPIO_Pin= TRACK2_PIN ; // 设置TRACK2引脚
	GPIO.GPIO_Mode=GPIO_Mode_IN_FLOATING; // 设置为浮空输入模式
	//GPIO.GPIO_Speed = GPIO_Speed_50MHz; // 可选
	GPIO_Init( TRACK2_PORT, &GPIO); // 初始化TRACK2端口
	GPIO_ResetBits(TRACK2_PORT,TRACK2_PIN); // 复位TRACK2引脚
	
	
	
	
	
	TRACK3_APBxClock_FUN( TRACK3_GPIO_CLK ,ENABLE ); // 使能TRACK3对应GPIO时钟
	GPIO.GPIO_Pin= TRACK3_PIN; // 设置TRACK3引脚
	GPIO.GPIO_Mode=GPIO_Mode_IN_FLOATING; // 设置为浮空输入模式
	//GPIO.GPIO_Speed = GPIO_Speed_50MHz; // 可选
	GPIO_Init(TRACK3_PORT, &GPIO); // 初始化TRACK3端口
	GPIO_ResetBits(TRACK3_PORT,TRACK3_PIN); // 复位TRACK3引脚
	
	
	
	
	TRACK4_APBxClock_FUN( TRACK4_GPIO_CLK ,ENABLE ); // 使能TRACK4对应GPIO时钟
	GPIO.GPIO_Pin= TRACK4_PIN ; // 设置TRACK4引脚
	GPIO.GPIO_Mode=GPIO_Mode_IN_FLOATING; // 设置为浮空输入模式
	//GPIO.GPIO_Speed = GPIO_Speed_50MHz; // 可选
	GPIO_Init(TRACK4_PORT, &GPIO); // 初始化TRACK4端口
	GPIO_ResetBits(TRACK4_PORT,TRACK4_PIN); // 复位TRACK4引脚
}

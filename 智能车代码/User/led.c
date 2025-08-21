/**
  ******************************************************************************
  * @file    bsp_led.c
  * @author  fire
  * @version V1.0
  * @date    2013-xx-xx
  * @brief   LED控制模块
  * @details 实现LED灯的控制功能，包括：
  * - LED GPIO初始化
  * - LED开关控制
  * - LED状态切换
  * 
  * 依赖模块：
  * - led.h: LED控制头文件
  * - stm32f10x.h: STM32标准外设库
  ******************************************************************************
  * @attention
  *
  * 实验平台:野火 F103-指南者 STM32开发板 
  * 论坛    :http://www.firebbs.cn
  * 淘宝    :https://fire-stm32.taobao.com
  *
  ******************************************************************************
  */
  
#include "led.h"   

 /**
  * @brief  ��ʼ������LED��IO
  * @param  ��
  * @retval ��
  */
void LED_GPIO_Config(void)
{		
		/* 定义GPIO初始化结构体 */
		GPIO_InitTypeDef GPIO_InitStructure;

		/* 使能LED相关GPIO时钟 */
		RCC_APB2PeriphClockCmd( LED1_GPIO_CLK | LED2_GPIO_CLK | LED3_GPIO_CLK, ENABLE);
		/* 选择要控制的GPIO引脚 - LED1 */
		GPIO_InitStructure.GPIO_Pin = LED1_GPIO_PIN;	

		/* 设置GPIO模式为通用推挽输出 */
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;   

		/* 设置GPIO输出速率为50MHz */   
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; 

		/* 调用库函数初始化GPIO */
		GPIO_Init(LED1_GPIO_PORT, &GPIO_InitStructure);	
		
		/* 选择要控制的GPIO引脚 - LED2 */
		GPIO_InitStructure.GPIO_Pin = LED2_GPIO_PIN;

		/* 调用库函数初始化GPIO */
		GPIO_Init(LED2_GPIO_PORT, &GPIO_InitStructure);
		
		/* 选择要控制的GPIO引脚 - LED3 */
		GPIO_InitStructure.GPIO_Pin = LED3_GPIO_PIN;

		/* 调用库函数初始化GPIO */
		GPIO_Init(LED3_GPIO_PORT, &GPIO_InitStructure);

		/* 关闭LED1 - 设置GPIO输出高电平 */
		GPIO_SetBits(LED1_GPIO_PORT, LED1_GPIO_PIN);
		
		/* 关闭LED2 - 设置GPIO输出高电平 */
		GPIO_SetBits(LED2_GPIO_PORT, LED2_GPIO_PIN);	 
    
    /* 关闭LED3 - 设置GPIO输出高电平 */
		GPIO_SetBits(LED3_GPIO_PORT, LED3_GPIO_PIN);
}

/*********************************************END OF FILE**********************/

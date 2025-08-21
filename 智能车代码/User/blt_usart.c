#include "blt_usart.h"
#include "led_tim.h"
#include "main.h"
#include "718blt.h"
#include <stdio.h>

/* 蓝牙串口通信信息结构体，用于存储中断接收到的数据 */
serialPortInfo blueToothInfo;

/**
 * @brief 蓝牙模块初始化函数
 * @details 完成以下初始化：
 * 1. 配置蓝牙串口通信参数
 * 2. 初始化电机
 * 3. 初始化LED
 * 4. 进入主循环处理蓝牙数据
 */
void Blt_Init(void)
{	
	Blt_USART_Config();  // 配置蓝牙串口
	MOTO_Init();         // 初始化电机
	LED_Init();          // 初始化LED
	printf("Start!\n\n\n\n");  // 打印启动信息
	while(1) Blt_Data();  // 主循环处理蓝牙数据
}

/**
 * @brief 蓝牙数据处理函数
 * @details 在主循环中持续调用，处理接收到的蓝牙指令
 */
void Blt_Data(void)
{
	serialPortexec(&blueToothInfo);  // 执行蓝牙串口数据处理
}

/**
 * @brief 蓝牙USART配置函数
 * @details 配置蓝牙通信所需的：
 * 1. GPIO引脚（TX和RX）
 * 2. USART参数（波特率、数据位等）
 * 3. 中断优先级
 * 4. 使能接收中断
 */
void Blt_USART_Config(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	USART_InitTypeDef USART_InitStructure;

	/* 使能USART和GPIO时钟 */
	BLT_USART_APBxClock_FUN(BLT_USART_CLK, ENABLE);  // 使能USART时钟
	BLT_USART_GPIO_APBxClock_FUN(BLT_USART_GPIO_CLK, ENABLE);  // 使能GPIO时钟

	/* 配置USART发送引脚 */
	GPIO_InitStructure.GPIO_Pin = BLT_USART_TX_PIN;  // 选择TX引脚
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;  // 复用推挽输出
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;  // 输出速率50MHz
	GPIO_Init(BLT_USART_TX_PORT, &GPIO_InitStructure);  // 初始化TX引脚
	    
	/* 配置USART接收引脚 */
	GPIO_InitStructure.GPIO_Pin = BLT_USART_RX_PIN;  // 选择RX引脚
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;  // 浮空输入
	GPIO_Init(BLT_USART_RX_PORT, &GPIO_InitStructure);  // 初始化RX引脚
	  
	/* 配置USART工作参数 */
	USART_InitStructure.USART_BaudRate = BLT_USART_BAUD_RATE;  // 设置波特率
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;  // 8位数据位
	USART_InitStructure.USART_StopBits = USART_StopBits_1;  // 1位停止位
	USART_InitStructure.USART_Parity = USART_Parity_No;  // 无奇偶校验
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;  // 无硬件流控
	USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;  // 收发模式

	USART_Init(BLT_USARTx, &USART_InitStructure);  // 初始化USART
	
	/* 配置中断 */
	NVIC_Configuration();  // 配置NVIC中断优先级
	USART_ITConfig(BLT_USARTx, USART_IT_RXNE, ENABLE);  // 使能接收中断

	/* 使能USART */
	USART_Cmd(BLT_USARTx, ENABLE);  // 使能USART
	USART_ClearFlag(BLT_USARTx, USART_FLAG_TC);  // 清除发送完成标志
}
/**
 * @brief 中断控制器NVIC配置函数
 * @details 配置USART中断优先级：
 * 1. 设置中断分组为Group_0
 * 2. 配置USART中断通道
 * 3. 设置抢占优先级和子优先级
 */
void NVIC_Configuration(void)
{
    NVIC_InitTypeDef NVIC_InitStructure;
    
    /* 配置NVIC中断分组为Group_0 */
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_0);

    /* 配置USART中断 */
    NVIC_InitStructure.NVIC_IRQChannel = BLT_USART_IRQ;  // 选择USART中断通道
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;  // 抢占优先级1
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;  // 子优先级1
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;  // 使能中断通道
    NVIC_Init(&NVIC_InitStructure);  // 初始化NVIC
}

/**
 * @brief USART中断处理函数
 * @details 处理USART接收中断：
 * 1. 检查是否为接收中断
 * 2. 读取接收到的数据
 * 3. 将数据添加到蓝牙信息结构体中
 */
void BLT_USART_IRQHandler(void)
{	
	uint8_t ucTemp;
	/* 判断是否为接收寄存器非空中断 */
	if(USART_GetITStatus(BLT_USARTx, USART_IT_RXNE) != RESET)
	{		
		ucTemp = USART_ReceiveData(BLT_USARTx);  // 读取接收到的数据
		addSerialPortDate(ucTemp, &blueToothInfo);  // 将数据添加到蓝牙信息结构体
	}	 
}

/**
 * @brief printf重定向函数
 * @param ch 要发送的字符
 * @param f 文件指针（未使用）
 * @return 发送的字符
 * @note 如果不需要printf功能，可以删除此函数
 */
int fputc(int ch, FILE *f)
{
	/* 发送一个字节数据到USART */
	USART_SendData(BLT_USARTx, (uint8_t) ch);
	
	/* 等待发送完毕 */
	while (USART_GetFlagStatus(BLT_USARTx, USART_FLAG_TXE) == RESET);
	
	return (ch);
}

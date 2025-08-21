#include "usart.h"

/**
 * @brief 蓝牙模块初始化函数
 * 初始化蓝牙模块的USART通信接口
 * 调用USART_Blt_Config()配置蓝牙模块的串口参数
 */
void Blt_Init(void)
{	
	USART_Blt_Config(); // 配置蓝牙USART通信参数
}
/**
 * @brief 蓝牙数据收发处理函数
 * 处理蓝牙模块的数据收发中断
 * 调用Blt_USART_IRQHandler()处理USART中断
 */
void Blt_Data(void)
{
	Blt_USART_IRQHandler(); // 处理蓝牙USART中断
}
	
	
	
	
	
	
	
	
	
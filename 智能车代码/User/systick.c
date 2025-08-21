#include "systick.h"

/**
 * @brief 微秒级延时函数
 * @param nus 要延时的微秒数
 * @note 使用SysTick定时器实现精确微秒级延时
 *       系统时钟为72MHz，SysTick每9个时钟周期计数一次
 */
void Delay_us(u32 nus)				
{
	u32 temp;
	// 设置重装载值，nus*9是因为SysTick每9个时钟周期计数一次(72MHz/8=9MHz)
	SysTick->LOAD=(u32)nus*9; 				 	
	// 清除当前计数值
	SysTick->VAL =0x00; 				
	// 使能SysTick定时器，使用处理器时钟源
	SysTick->CTRL|=0x01;				
	// 等待延时完成
	do
	{
		// 读取控制状态寄存器
		temp=SysTick->CTRL;				
	}
   // 检查定时器是否仍在运行且未计数到0
   while ((temp & 0x01) && (!(temp & (1 << 16)))); 
	// 关闭SysTick定时器
	SysTick->CTRL=0x00;						
	// 清除当前计数值
	SysTick->VAL=0x00;						
}

/**
 * @brief 毫秒级延时函数
 * @param nms 要延时的毫秒数
 * @note 通过循环调用Delay_us(1000)实现毫秒级延时
 */
void Delay_ms(u32 nms)
{
	int i;
	// 循环nms次，每次延时1ms
	for(i=0;i<nms;i++)
	{
		Delay_us(1000);
	}
}

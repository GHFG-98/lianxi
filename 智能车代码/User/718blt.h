#ifndef __SERIALPORT_H__
#define __SERIALPORT_H__

#include <stm32f10x.h>
#define BUFFERSIZE 20 // 串口接收缓冲区大小，一般不需要修改

typedef enum    // 串口信息类型枚举
{
	Function1Clicked = 0x01, // 功能1按钮按下
	Function2Clicked = 0x02, // 功能2按钮按下
	Function3Clicked = 0x04, // 功能3按钮按下
	Function4Clicked = 0x08, // 功能4按钮按下
	FSTOPClicked     = 0x10, // 急停按钮按下
	ReservedFunction = 0x20  // 保留功能位
} serialPortInformationType;


typedef struct		// 串口信息结构体
{
	int GoSpeed;		// 当前前进速度
	int GoSpeedOld;		// 上一次前进速度
	int TurnSpeed;		// 当前转向速度
	int TurnSpeedOld;	// 上一次转向速度
	uint8_t OtherInfo;	// 其他信息(按钮状态等)
	unsigned char serialPortQueueBuffer[BUFFERSIZE+5];	// 串口接收缓冲区
} serialPortInfo;


extern void addSerialPortDate(unsigned char data,serialPortInfo *this); // 向缓冲区添加串口数据
extern void serialPortexec(serialPortInfo *serialPortInfo);						// 在while循环中处理串口信息
extern void speedchangeEvent(int xSpeed,int ySpeed);							// 速度变化事件处理函数
extern void function1ButtonClickedEvent(void);				// 功能1按钮点击事件处理
extern void function2ButtonClickedEvent(void);				// 功能2按钮点击事件处理
extern void function3ButtonClickedEvent(void);				// 功能3按钮点击事件处理
extern void function4ButtonClickedEvent(void);				// 功能4按钮点击事件处理
extern void stopButtonClickedEvent(void);					// 急停按钮点击事件处理

#endif

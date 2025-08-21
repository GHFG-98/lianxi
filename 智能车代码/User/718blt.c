/**
 * @file 718blt.c
 * @brief 蓝牙模块核心功能实现文件
 * 
 * 本文件实现智能车蓝牙通信的核心功能，包括：
 * 1. 蓝牙串口数据处理（速度、转向指令解析）
 * 2. 功能按钮事件处理（循迹模式控制等）
 * 3. 电机控制指令生成
 * 
 * 主要功能模块：
 * - addSerialPortDate(): 接收并缓存蓝牙数据
 * - processButton(): 处理功能按钮指令
 * - processData(): 解析速度/转向数据
 * - speedchangeEvent(): 根据指令生成电机控制信号
 * 
 * 依赖关系：
 * - 与main.h中定义的全局变量交互
 * - 与motor.h中定义的电机控制函数交互
 */
#include "718blt.h" // 包含蓝牙模块的头文件
#include "main.h" // 包含主程序头文件
#include <stdio.h> // 包含标准输入输出库

// 事件错误处理函数
void EventError()
{
	printf("\nif you see this, it means you DO NOT add your own function\n"); // 打印错误提示信息，提示用户未添加自定义函数
	printf("for more information,please look at http://zzshub.cn/\n"); // 提供更多信息的链接
}

// 将接收到的数据添加到串口信息结构体的缓冲区中
void addSerialPortDate(unsigned char data,serialPortInfo *this)
{
	char i; // 声明循环变量
	// 将缓冲区中的数据向前移动一位，为新数据腾出空间
	for(i=0;i<BUFFERSIZE;i++)
	{
		this->serialPortQueueBuffer[i]=this->serialPortQueueBuffer[i+1]; // 数据前移
	}
	this->serialPortQueueBuffer[BUFFERSIZE]=data; // 将新数据存入缓冲区末尾
}

// 处理按钮事件
void processButton(serialPortInfo *this)
{
	char i; // 声明循环变量
	// 遍历串口数据缓冲区
	for(i=0;i<BUFFERSIZE;i++)
	{
		// 检查是否接收到功能键指令 ('F')
		if(this->serialPortQueueBuffer[i]=='F')
		{
			this->serialPortQueueBuffer[i]=0; // 清除指令标识符
			// 根据 'F' 后面的字符判断是哪个功能键被按下
			if(this->serialPortQueueBuffer[i+1]=='1')
			{
				function1ButtonClickedEvent(); // 调用功能键1事件处理函数
			}
			else if(this->serialPortQueueBuffer[i+1]=='2')
			{
				function2ButtonClickedEvent(); // 调用功能键2事件处理函数
			}
			else if(this->serialPortQueueBuffer[i+1]=='3')
			{
				function3ButtonClickedEvent(); // 调用功能键3事件处理函数
			}
			else if(this->serialPortQueueBuffer[i+1]=='4')
			{
				function4ButtonClickedEvent(); // 调用功能键4事件处理函数
			}
			else if(this->serialPortQueueBuffer[i+1]=='S')
			{
				stopButtonClickedEvent(); // 调用停止按钮事件处理函数
			}
		}
	}
}


// 处理接收到的数据（速度和转向）
void processData(serialPortInfo *this)
{
	char i=0; // 声明并初始化循环变量
	// 遍历串口数据缓冲区，注意边界防止越界访问
	for(i=0;i<BUFFERSIZE-2;i++)
	{
		// 检查是否接收到前进/后退速度指令 ('X')
		if(this->serialPortQueueBuffer[i]=='X')
		{
			this->serialPortQueueBuffer[i]=0; // 清除指令标识符
			this->GoSpeedOld=this->GoSpeed; // 保存旧的速度值
			// 解析速度值（两位数字）
			this->GoSpeed = (int)(10*(this->serialPortQueueBuffer[i+1]-'0') + (this->serialPortQueueBuffer[i+2]-'0'));

			// 检查速度值的第二位是否为有效数字，无效则速度置零
			if(this->serialPortQueueBuffer[i+2]>'9' || this->serialPortQueueBuffer[i+2]<'0')
				this->GoSpeed=0;

			// 检查是否为负速度（后退）
			if(this->serialPortQueueBuffer[i+1]=='-')
				// 解析负速度值
				this->GoSpeed = -(int)(10*(this->serialPortQueueBuffer[i+2]-'0') + (this->serialPortQueueBuffer[i+3]-'0'));

			// 速度值范围限制（防止异常值）
			if(this->GoSpeed>99)
				this->GoSpeed=0;
			if(this->GoSpeed<-99)
				this->GoSpeed=0;

			// 如果速度发生变化，则调用速度变化事件处理函数
			if(this->GoSpeed!=this->GoSpeedOld)
				speedchangeEvent(this->GoSpeed,this->TurnSpeed);
		}


		// 检查是否接收到转向速度指令 ('Y')
		else if(this->serialPortQueueBuffer[i]=='Y')
		{
			this->serialPortQueueBuffer[i]=0; // 清除指令标识符
			this->TurnSpeedOld=this->TurnSpeed; // 保存旧的转向速度值
			// 解析转向速度值（两位数字）
			this->TurnSpeed = (int)(10*(this->serialPortQueueBuffer[i+1]-'0') + (this->serialPortQueueBuffer[i+2]-'0'));

			// 检查转向速度值的第二位是否为有效数字，无效则转向速度置零
			if(this->serialPortQueueBuffer[i+2]>'9' || this->serialPortQueueBuffer[i+2]<'0')
				this->TurnSpeed=0;

			// 检查是否为负转向速度（左转）
			if(this->serialPortQueueBuffer[i+1]=='-')
				// 解析负转向速度值
				this->TurnSpeed = -(int)(10*(this->serialPortQueueBuffer[i+2]-'0') + (this->serialPortQueueBuffer[i+3]-'0'));

			// 转向速度值范围限制（防止异常值）
			if(this->TurnSpeed>99)
				this->TurnSpeed=0;
			if(this->TurnSpeed<-99)
				this->TurnSpeed=0;

			// 如果转向速度发生变化，则调用速度变化事件处理函数
			if(this->TurnSpeed!=this->TurnSpeedOld)
				speedchangeEvent(this->GoSpeed,this->TurnSpeed);
		}

	}
}

// 串口数据执行函数，调用按钮处理和数据处理
void serialPortexec(serialPortInfo *serialPortInfo)
{
	processButton(serialPortInfo); // 处理按钮事件
	processData(serialPortInfo); // 处理速度和转向数据
}

// 速度变化事件处理函数 (弱定义，允许用户在其他地方重写)
__weak void speedchangeEvent(int xSpeed,int ySpeed)
{
	//MOTO_Init(); // 可能需要初始化电机（被注释掉了）
	printf("\nxSpeed=%d  ySpeed=%d\n",xSpeed,ySpeed); // 打印当前速度和转向值
	// 根据速度和转向值控制电机
	if(xSpeed<0) // 如果是后退
	{
		xSpeed=(0-xSpeed); // 取速度绝对值
		if(ySpeed<=0) // 如果是左转或直行后退
		{
			// 设置电机PWM占空比，控制左右轮转速实现后退和左转/直行
			TIM_SetCompare1(GENERAL_TIM,0); // 左前轮
			TIM_SetCompare2(GENERAL_TIM,10*xSpeed/2); // 左后轮
			TIM_SetCompare3(GENERAL_TIM,0); // 右前轮
			TIM_SetCompare4(GENERAL_TIM,10*(xSpeed+ySpeed)/2); // 右后轮 (ySpeed为负或0)
		}
		else if(ySpeed>0) // 如果是右转后退
		{
			// 设置电机PWM占空比，控制左右轮转速实现后退和右转
			TIM_SetCompare1(GENERAL_TIM,0); // 左前轮
			TIM_SetCompare2(GENERAL_TIM,10*(xSpeed+ySpeed)/2); // 左后轮 (ySpeed为正)
			TIM_SetCompare3(GENERAL_TIM,0); // 右前轮
			TIM_SetCompare4(GENERAL_TIM,10*xSpeed/2); // 右后轮
		}
	//MOTO_Back_Ctrl(); // 可能需要调用后退控制函数（被注释掉了）
	}
	else if(xSpeed>=0) // 如果是前进或停止
	{
		if(ySpeed<=0) // 如果是左转或直行前进
		{
			// 设置电机PWM占空比，控制左右轮转速实现前进和左转/直行
			TIM_SetCompare1(GENERAL_TIM,10*xSpeed/2); // 左前轮
			TIM_SetCompare2(GENERAL_TIM,0); // 左后轮
			TIM_SetCompare3(GENERAL_TIM,10*(xSpeed+ySpeed)/2); // 右前轮 (ySpeed为负或0)
			TIM_SetCompare4(GENERAL_TIM,0); // 右后轮
		}
		else if(ySpeed>0) // 如果是右转前进
		{
			// 设置电机PWM占空比，控制左右轮转速实现前进和右转
			TIM_SetCompare1(GENERAL_TIM,10*(xSpeed+ySpeed)/2); // 左前轮 (ySpeed为正)
			TIM_SetCompare2(GENERAL_TIM,0); // 左后轮
			TIM_SetCompare3(GENERAL_TIM,10*xSpeed/2); // 右前轮
			TIM_SetCompare4(GENERAL_TIM,0); // 右后轮
		}
	//MOTO_Ctrl(); // 可能需要调用前进控制函数（被注释掉了）
	}
}

// 功能键1事件处理函数 (弱定义)
// 当蓝牙接收到功能键1(F1)按下指令时触发
// 功能：启动循迹模式并设置catch标志为1
__weak void function1ButtonClickedEvent()
{
	/**
	 * 功能键1(F1)按下事件处理函数
	 * 功能：启动智能车循迹模式
	 * 执行流程：
	 * 1. 打印启动信息到串口
	 * 2. 设置全局标志位catch为1(启动状态)
	 * 3. 调用xunji()函数进入循迹模式
	 * 4. 预留LED控制功能(当前未启用)
	 */
	printf("\nON\n"); // 打印启动信息
	catch=1; // 设置catch标志为1，表示启动状态
	xunji(); // 调用循迹函数，开始循迹模式
	//LED_Ctrl(); // 预留LED控制功能(已注释)
}

// 功能键2事件处理函数 (弱定义)
// 当蓝牙接收到功能键2(F2)按下指令时触发
// 功能：关闭循迹模式并设置catch标志为2
__weak void function2ButtonClickedEvent()
{
	/**
	 * 功能键2(F2)按下事件处理函数
	 * 功能：关闭智能车循迹模式
	 * 执行流程：
	 * 1. 打印关闭信息到串口
	 * 2. 设置全局标志位catch为2(关闭状态)
	 * 3. 调用xunji()函数退出循迹模式
	 * 4. 预留LED控制功能(当前未启用)
	 */
	printf("\nOFF\n"); // 打印关闭信息
	catch=2; // 设置catch标志为2，表示关闭状态
	xunji(); // 调用循迹函数(可能需要根据catch值改变行为)
	//LED_Ctrl(); // 预留LED控制功能(已注释)
}

// 功能键3事件处理函数 (弱定义)
// 当蓝牙接收到功能键3(F3)按下指令时触发
// 功能：打印按键信息并调用错误处理函数
// 注意：这是一个未实现功能的占位函数
__weak void function3ButtonClickedEvent()
{
	/**
	 * 功能键3(F3)按下事件处理函数
	 * 功能：预留功能键3处理(当前未实现)
	 * 执行流程：
	 * 1. 打印按键信息到串口
	 * 2. 调用EventError()提示用户功能未实现
	 * 注意：这是一个占位函数，需要用户根据实际需求实现
	 */
	printf("\nfunction3ButtonClicked\n"); // 打印按键信息
	EventError(); // 调用错误处理函数，提示未实现功能
}

// 功能键4事件处理函数 (弱定义)
// 当蓝牙接收到功能键4(F4)按下指令时触发
// 功能：打印按键信息并调用错误处理函数
// 注意：这是一个未实现功能的占位函数
__weak void function4ButtonClickedEvent()
{
	/**
	 * 功能键4(F4)按下事件处理函数
	 * 功能：预留功能键4处理(当前未实现)
	 * 执行流程：
	 * 1. 打印按键信息到串口
	 * 2. 调用EventError()提示用户功能未实现
	 * 注意：这是一个占位函数，需要用户根据实际需求实现
	 */
	printf("\nfunction4ButtonClicked\n"); // 打印按键信息
	EventError(); // 调用错误处理函数，提示未实现功能
}

// 停止按钮事件处理函数 (弱定义)
// 当蓝牙接收到停止按钮(S)按下指令时触发
// 功能：立即停止所有电机运动
__weak void stopButtonClickedEvent()
{
	//MOTO_Init(); // 预留电机初始化功能(已注释)
	TIM_SetCompare1(GENERAL_TIM,0); // 设置左前轮PWM占空比为0
	TIM_SetCompare2(GENERAL_TIM,0); // 设置左后轮PWM占空比为0
	TIM_SetCompare3(GENERAL_TIM,0); // 设置右前轮PWM占空比为0
	TIM_SetCompare4(GENERAL_TIM,0); // 设置右后轮PWM占空比为0
}

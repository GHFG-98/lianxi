#include "main.h"
#include "xunji.h"

/* 全局变量定义 */
int time = 0;                  // 用于计时的全局变量
unsigned int TimeTick_1ms = 0; // 1ms定时器中断计数器，每次中断加1

/**
 * @brief 巡线主控制函数
 * @details 实现智能车的巡线功能，包含以下步骤：
 * 1. 初始化电机和定时器
 * 2. 进入巡线控制循环
 * 3. 按时间片轮询执行不同任务：
 *    - 0~t1: 蓝牙通信
 *    - t1~t2: 检测黑线位置
 *    - t2~t3: 控制小车运动
 *    - t3~t4: 预留时间片
 */
void xunji(void)
{
		// 初始化电机和定时器
		MOTO_Init();      // 初始化电机控制
		BASIC_TIM_Init(); // 初始化基本定时器

		// 巡线控制主循环
		while(catch == 1)
		{
			// 时间片1：蓝牙通信(0-t1)
			if(TimeTick_1ms < t1)
			{
				Blt_Data(); // 处理蓝牙数据
			}
			// 时间片2：黑线检测(t1-t2)
			else if(TimeTick_1ms < t2)
			{
				BlackLineCheck(); // 检测黑线位置并计算偏差
			}
			// 时间片3：电机控制(t2-t3)
			else if(TimeTick_1ms < t3)
			{
				CarControl(); // 根据偏差控制电机运动
			}
			// 时间片4：预留(t3-t4)
			else if(TimeTick_1ms < t4)
			{
				// 预留时间片，可用于扩展功能
			}
			// 时间片结束，重新开始新的周期
			else
			{
				TimeTick_1ms = 0; // 计数器清零，开始新的周期
			}
		}
}

/**
 * @brief 巡线传感器GPIO初始化配置函数
 * @details 配置5个巡线传感器对应的GPIO引脚：
 * 1. 使能GPIO时钟
 * 2. 配置引脚为上拉输入模式
 * 3. 设置引脚速度为50MHz
 * @note 所有传感器使用相同的GPIO配置
 */
void Sensor_GPIO_Config(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;     // 定义GPIO初始化结构体

	// 使能传感器GPIO时钟
	RCC_APB2PeriphClockCmd(Sensor_GPIO_CLK, ENABLE);

	// 配置所有传感器引脚
	GPIO_InitStructure.GPIO_Pin = Sensor1_Pin | Sensor2_Pin | 
														Sensor3_Pin | Sensor4_Pin | 
														Sensor5_Pin;  // 选择所有传感器引脚
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;    // 设置为上拉输入模式
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; // 设置引脚速度为50MHz

	// 初始化GPIO配置
	GPIO_Init(Sensor1_PORT, &GPIO_InitStructure);
}

/* 全局变量定义 */
int Center_error = 0;    // 小车偏离黑线的偏差值
int BlackDot_number = 0; // 检测到黑线的传感器数量

/**
 * @brief 黑线位置检测函数
 * @details 通过5个传感器检测黑线位置并计算偏差：
 * 1. 读取每个传感器状态
 * 2. 根据传感器位置权重计算偏差
 * 3. 计算平均偏差值
 * 
 * @note 
 * - 每个传感器检测到黑线时，累加其对应的权重
 * - 最终偏差值通过权重平均值计算得出
 * - 使用jicun变量保存上一次有效的传感器数量
 */
void BlackLineCheck(void)
{ 
	int jicun = 1;           // 记录上一次有效的传感器数量
	Center_error = 0;        // 清零偏差值
	BlackDot_number = 0;     // 清零检测到黑线的传感器计数

	// 检测传感器1（最左侧）
	if(GPIO_ReadInputDataBit(Sensor1_PORT, Sensor1_Pin) == BLACK_Value)
	{
		Center_error += WEIGHT_Sensor1;  // 累加传感器1的权重
		BlackDot_number++;               // 计数器加1
		jicun = BlackDot_number;         // 更新有效传感器数量
	}

	// 检测传感器2（左侧）
	if(GPIO_ReadInputDataBit(Sensor2_PORT, Sensor2_Pin) == BLACK_Value)
	{
		Center_error += WEIGHT_Sensor2;  // 累加传感器2的权重
		BlackDot_number++;
		jicun = BlackDot_number;
	}

	// 检测传感器3（中间）
	if(GPIO_ReadInputDataBit(Sensor3_PORT, Sensor3_Pin) == BLACK_Value)
	{
		Center_error += WEIGHT_Sensor3;  // 累加传感器3的权重
		BlackDot_number++;
		jicun = BlackDot_number;
	}

	// 检测传感器4（右侧）
	if(GPIO_ReadInputDataBit(Sensor4_PORT, Sensor4_Pin) == BLACK_Value)
	{
		Center_error += WEIGHT_Sensor4;  // 累加传感器4的权重
		BlackDot_number++;
		jicun = BlackDot_number;
	}

	// 检测传感器5（最右侧）
	if(GPIO_ReadInputDataBit(Sensor5_PORT, Sensor5_Pin) == BLACK_Value)
	{
		Center_error += WEIGHT_Sensor5;  // 累加传感器5的权重
		BlackDot_number++;
		jicun = BlackDot_number;
	}
	 
	// 计算平均偏差值
	if(BlackDot_number != 0)
	{
		// 当前有传感器检测到黑线，使用当前传感器数量求平均
		Center_error = Center_error / BlackDot_number;
	}
	else if(BlackDot_number == 0 && jicun != 0)
	{
		// 当前没有传感器检测到黑线，但之前有检测到，使用上次的传感器数量
		while(BlackDot_number == 0 && jicun != 0)
			Center_error = Center_error / jicun;
	}
	else 
	{
		// 都没有检测到黑线，使用默认值
		Center_error = Center_error / jicun;
	}
}

/**
 * @brief 左电机速度控制函数
 * @param speed 电机速度，正值表示正转，负值表示反转
 * @details 
 * 1. 通过TIM2的通道1和2控制左电机转速和方向
 * 2. 对应引脚为PA0和PA1
 * 3. 速度控制原理：
 *    - 正转：通道1输出PWM，通道2输出0
 *    - 反转：通道1输出0，通道2输出PWM
 *    - PWM占空比决定速度大小
 */
void LeftMotorSpeed(int speed)
{
	// 正向旋转
	if(speed > 0)
	{
		// 限制最大速度
		if(speed > PWM_MAX)
		{
			speed = PWM_MAX;
		}
		// 设置PWM占空比：通道1为速度值，通道2为0
		TIM_SetCompare1(TIM2, speed);  // PA0输出PWM
		TIM_SetCompare2(TIM2, 0);      // PA1输出0
	}
	// 反向旋转
	else
	{
		speed = speed * (-1);  // 取速度绝对值
		// 限制最大速度
		if(speed > PWM_MAX)
		{
			speed = PWM_MAX;
		}
		// 设置PWM占空比：通道1为0，通道2为速度值
		TIM_SetCompare1(TIM2, 0);      // PA0输出0
		TIM_SetCompare2(TIM2, speed);  // PA1输出PWM
	}
}

/**
 * @brief 右电机速度控制函数
 * @param speed 电机速度，正值表示正转，负值表示反转
 * @details 
 * 1. 通过TIM2的通道3和4控制右电机转速和方向
 * 2. 对应引脚为PA2和PA3
 * 3. 速度控制原理：
 *    - 正转：通道3输出PWM，通道4输出0
 *    - 反转：通道3输出0，通道4输出PWM
 *    - PWM占空比决定速度大小
 */
void RightMotorSpeed(int speed)
{
	// 正向旋转
	if(speed > 0)
	{
		// 限制最大速度
		if(speed > PWM_MAX)
		{
			speed = PWM_MAX;
		}
		// 设置PWM占空比：通道3为速度值，通道4为0
		TIM_SetCompare3(TIM2, speed);  // PA2输出PWM
		TIM_SetCompare4(TIM2, 0);      // PA3输出0
	}
	// 反向旋转
	else
	{
		speed = speed * (-1);  // 取速度绝对值
		// 限制最大速度
		if(speed > PWM_MAX)
		{
			speed = PWM_MAX;
		}
		// 设置PWM占空比：通道3为0，通道4为速度值
		TIM_SetCompare3(TIM2, 0);      // PA2输出0
		TIM_SetCompare4(TIM2, speed);  // PA3输出PWM
	}
}

/**
 * @brief 小车运动控制函数
 * @details 根据巡线偏差实现差速转向控制：
 * 1. 计算转向速度：偏差越大，转向速度越大
 * 2. 计算前进速度：偏差越大，前进速度越小
 * 3. 左右轮差速实现转向：
 *    - 左转：左轮减速，右轮加速
 *    - 右转：左轮加速，右轮减速
 */
void CarControl(void)
{
	// 定义速度变量
	int Speed_Forward = 0; // 小车前进的基础速度
	int Speed_Turn = 0;    // 小车转向的速度
	int Speed_Left = 0;    // 左电机的最终速度
	int Speed_Right = 0;   // 右电机的最终速度

	// 计算转向速度：偏差乘以比例系数30
	Speed_Turn = Center_error * 30;

	// 计算前进速度：基础速度200减去偏差值的10倍
	Speed_Forward = 200 - Center_error * 10;

	// 计算左右轮最终速度
	Speed_Left = Speed_Forward - Speed_Turn;   // 左轮速度
	Speed_Right = Speed_Forward + Speed_Turn;  // 右轮速度

	// 控制左右电机转动
	LeftMotorSpeed(Speed_Left);    // 设置左电机速度
	RightMotorSpeed(Speed_Right);  // 设置右电机速度
}
/**
 * @brief 基本定时器初始化函数
 * @details 完成基本定时器的初始化配置，包含以下步骤：
 * 1. 配置定时器中断优先级和中断向量
 * 2. 设置定时器的工作模式和时基单元
 */
void BASIC_TIM_Init(void)
{
	BASIC_TIM_NVIC_Config();  // 配置定时器中断
	BASIC_TIM_Mode_Config();  // 配置定时器模式
}
/**
 * @brief 基本定时器中断配置函数
 * @details 配置定时器的中断优先级和中断向量：
 * 1. 设置中断优先级分组为组0
 * 2. 配置中断源为基本定时器
 * 3. 设置抢占优先级和子优先级
 * 4. 使能中断通道
 */
static void BASIC_TIM_NVIC_Config(void)
{
    NVIC_InitTypeDef NVIC_InitStructure; 
    
    // 设置中断优先级分组为0
    NVIC_PriorityGroupConfig(NVIC_PriorityGroup_0);
    
    // 配置中断源
    NVIC_InitStructure.NVIC_IRQChannel = BASIC_TIM_IRQ;
    // 设置抢占优先级为0
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
    // 设置子优先级为3
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 3;
    // 使能中断通道
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    
    // 初始化NVIC配置
    NVIC_Init(&NVIC_InitStructure);
}
/**
 * @brief 基本定时器工作模式配置函数
 * @details 配置定时器的工作参数：
 * 1. 使能定时器时钟（内部时钟CK_INT=72M）
 * 2. 设置自动重装载值和预分频值
 * 3. 配置定时器工作模式
 * 4. 使能定时器更新中断
 * 5. 启动定时器
 */
static void BASIC_TIM_Mode_Config(void)
{
    TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;
    
    // 使能定时器时钟，内部时钟CK_INT=72M
    BASIC_TIM_APBxClock_FUN(BASIC_TIM_CLK, ENABLE);
    
    // 自动重装载寄存器的值，累计TIM_Period+1个频率后产生一个更新或中断
    TIM_TimeBaseStructure.TIM_Period = BASIC_TIM_Period;
    
    // 设置预分频值
    TIM_TimeBaseStructure.TIM_Prescaler = BASIC_TIM_Prescaler;
    
    // 时钟分频因子，基本定时器没有，不用设置
    //TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;
    
    // 计数器计数模式，基本定时器只能向上计数，没有计数模式的设置
    //TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
    
    // 重复计数器的值，基本定时器没有，不用设置
    //TIM_TimeBaseStructure.TIM_RepetitionCounter = 0;
    
    // 初始化定时器
    TIM_TimeBaseInit(BASIC_TIM, &TIM_TimeBaseStructure);
    
    // 清除定时器更新中断标志位
    TIM_ClearFlag(BASIC_TIM, TIM_FLAG_Update);
    
    // 使能定时器更新中断
    TIM_ITConfig(BASIC_TIM, TIM_IT_Update, ENABLE);
    
    // 使能定时器
    TIM_Cmd(BASIC_TIM, ENABLE);
}
/**
 * @brief TIM3定时器中断处理函数
 * @details 处理TIM3定时器的更新中断，主要功能：
 * 1. 检查是否发生更新中断
 * 2. 更新全局计时变量
 * 3. 更新时间片计数器
 * 4. 清除中断标志位
 */
void TIM3_IRQHandler(void)
{
	// 检查是否发生TIM3更新中断
	if (TIM_GetITStatus(TIM3, TIM_IT_Update) != RESET)
	{
		time++;           // 更新全局计时变量
		TimeTick_1ms++;    // 更新时间片计数器，用于时间片轮询调度
		// 清除TIM3更新中断标志位，为下一次中断做准备
		TIM_ClearITPendingBit(TIM3, TIM_FLAG_Update);
	}
}

/**
  ******************************************************************************
  * @file    main.c
  * @author  fire
  * @version V1.0
  * @date    2013-xx-xx
  * @brief   led显示Mpu6050数据
  ******************************************************************************
  * @attention
  *
  * 实验平台:秉火 F103-指南者 STM32 开发板 
  * 论坛    :http://www.firebbs.cn
  * 淘宝    :https://fire-stm32.taobao.com
  *
  ******************************************************************************
  */ 
    
  #include "stm32f10x.h"          // STM32F10x系列微控制器标准外设库
  #include "stm32f10x_it.h"       // STM32中断处理相关头文件
  #include "./systick/bsp_SysTick.h" // 系统滴答定时器驱动
  #include "./led/bsp_led.h"      // LED驱动
  #include "./mpu6050/mpu6050.h"  // MPU6050传感器驱动
  #include "./i2c/bsp_i2c.h"      // I2C总线驱动
  #include "./HC595/HC595.h"      // 74HC595数码管驱动
  #include "./filter/filter.h"    // 滤波算法
  #include "./sport/sport.h"      // 运动数据处理
  #include <math.h>               // 数学函数库
  
  // 数码管显示编码表(外部定义)
  extern unsigned char Tab[];
  
  /**
	* @brief  主函数
	* @param  无  
	* @retval 无
	*/
  int main(void)
  {
	  // 定义加速度计和陀螺仪原始数据数组
	  short Acel[3];  // 加速度计X/Y/Z轴数据
	  short Gyro[3];  // 陀螺仪X/Y/Y轴数据
	  
	  int chouyang = 10;  // 采样间隔时间(ms)
	  extern int flag;    // 外部定义的标志位
	  
	  // 定义三轴滤波数据结构体
	  struct data data_x; // X轴滤波数据
	  struct data data_y; // Y轴滤波数据
	  struct data data_z; // Z轴滤波数据
	  
	  // 陀螺仪和加速度计量程转换系数
	  float kg = 131;     // 陀螺仪量程转换系数(±250°/s模式下)
	  float ka = 16384.0; // 加速度计量程转换系数(±2g模式下)
	  
	  // 定义转换后的物理量变量
	  float Acel_X, Acel_Y, Acel_Z;  // 加速度计转换后的X/Y/Z轴值
	  float Gyro_X, Gyro_Y, Gyro_Z;  // 陀螺仪转换后的X/Y/Z轴值
	  float angle_x, angle_y, angle_z; // 计算得到的X/Y/Z轴角度
	  
	  // 初始化系统滴答定时器
	  SysTick_Init();
	  
	  /* LED 端口初始化 */
	  LED_GPIO_Config();
	  
	  // 数码管初始化
	  HC595_Init();    
	  
	  // I2C总线初始化
	  SysTick_Delay_Ms(1000);  // 延时1秒等待外设稳定
	  I2C_Bus_Init();
	  
	  // MPU6050传感器初始化
	  MPU6050_Init();
  
	  // 检测MPU6050是否存在
	  if (MPU6050ReadID() == 1) 
	  {        
		  // 主循环
		  while(1)
		  {
			  // 翻转LED2状态(指示程序运行)
			  LED2_TOGGLE;
  
			  // 延时指定采样时间
			  SysTick_Delay_Ms(chouyang);
			  
			  // 读取加速度计原始数据
			  MPU6050ReadAcc(Acel);
			  
			  // 读取陀螺仪原始数据
			  MPU6050ReadGyro(Gyro);
			  
			  // 计算三轴倾角(使用加速度计数据)
			  // 使用atan2函数计算角度，避免除以零问题
			  // 将弧度转换为角度(180/PI)
			  Acel_X = atan2(Acel[1]/ka, Acel[2]/ka) * (180)/PI;  // X轴角度
			  Acel_Y = atan2(Acel[0]/ka, Acel[2]/ka) * 180/PI;    // Y轴角度
			  Acel_Z = atan2(Acel[1]/ka, Acel[0]/ka) * 180/PI;    // Z轴角度
			  
			  // 陀螺仪量程转换(原始数据转换为°/s)          
			  Gyro_X = Gyro[0]/kg;  // X轴角速度
			  Gyro_Y = Gyro[1]/kg;  // Y轴角速度
			  Gyro_Z = Gyro[2]/kg;  // Z轴角速度
			  
			  // 卡尔曼滤波处理三轴数据
			  // 将加速度计和陀螺仪数据融合，得到更精确的角度
			  data_x = Kalman_Filter_X(Acel_X, -Gyro_X);  // X轴滤波
			  data_y = Kalman_Filter_Y(Acel_Y, -Gyro_Y);  // Y轴滤波
			  data_z = Kalman_Filter_Z(Acel_Z, -Gyro_Z);  // Z轴滤波
			  
			  // 从滤波结果中提取角度值
			  angle_x = data_x.angle;  // X轴最终角度
			  angle_y = data_y.angle;  // Y轴最终角度
			  angle_z = data_z.angle;  // Z轴最终角度
				  
			  // 调用运动数据处理函数，显示角度和原始数据
			  // 参数说明：
			  // 前三个参数是滤波后的角度
			  // 中间三个是加速度计数据(转换为g单位)
			  // 最后三个是陀螺仪数据(转换为°/s单位)
			  sport(angle_x, angle_y, angle_z, 
				   Acel[1]/1638.4, Acel[0]/1638.4, Acel[2]/1638.4,
				   Gyro[0]/1310, Gyro[1]/1310, Gyro[2]/1310);
		  }
	  }
	  else
	  {
		  // MPU6050检测失败的处理
		  LOAD_ON;  // 开启74HC595锁存
		  LOAD_OFF; // 关闭74HC595锁存
		  
		  // 在数码管上显示"----"表示错误
		  HC595_Show(Tab[15]);  // 显示"-"
		  HC595_Show(Tab[15]);  // 显示"-"
		  HC595_Show(Tab[15]);  // 显示"-"
		  HC595_Show(Tab[15]);  // 显示"-"
		  
		  SysTick_Delay_Ms(3000);  // 延时3秒
		  LED_RED;  // 点亮红色LED表示错误
  
		  while(1);  // 死循环，程序停止
	  }
  }
  /********************************************END OF FILE**********************/
  
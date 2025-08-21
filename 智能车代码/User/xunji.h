#ifndef __XUNJI_H__
#define __XUNJI_H__


///*************6个LED灯相关************************/
////宏定义LED灯对应的IO口，便于修改
//#define LED1_PORT  			GPIOC									//定义一些管脚
//#define LED2_PORT  			GPIOC
//#define LED3_PORT       GPIOC
//#define LED4_PORT       GPIOC

//#define LED1_Pin        GPIO_Pin_6
//#define LED2_Pin        GPIO_Pin_7
//#define LED3_Pin        GPIO_Pin_8
//#define LED4_Pin        GPIO_Pin_9

//#define LED5_PORT  GPIOD
//#define LED6_PORT  GPIOD

//#define LED5_Pin  GPIO_Pin_14
//#define LED6_Pin  GPIO_Pin_15

//#define LED_GPIO_CLK   RCC_APB2Periph_GPIOC  //LED灯所对应IO口的时钟源


/*************5个光电对管传感器相关************************/

#define Sensor1_PORT  		 GPIOA									//定义一些管脚
#define Sensor2_PORT  		 GPIOA
#define Sensor3_PORT       GPIOA
#define Sensor4_PORT       GPIOA
#define Sensor5_PORT       GPIOA

#define Sensor1_Pin        GPIO_Pin_8
#define Sensor2_Pin        GPIO_Pin_9
#define Sensor3_Pin        GPIO_Pin_10
#define Sensor4_Pin        GPIO_Pin_11
#define Sensor5_Pin        GPIO_Pin_12


#define Sensor_GPIO_CLK   RCC_APB2Periph_GPIOA  //光电对管传感器所对应IO口的时钟源

/****************时间片轮转算法相关变量**********************/
#define t1  10
#define t2  20
#define t3  30
#define t4  40
#define t5  50

//电机控制PWM的最大值，即周期寄存器的值
#define PWM_MAX 300

//每个光电对管传感器对应的小车偏离黑线的权值，传感器排布为从左向右依次为Sensor1 、Sensor2、Sensor3、Sensor4、Sensor5，Sensor3在小车中间
#define WEIGHT_Sensor1   30
#define WEIGHT_Sensor2   10
#define WEIGHT_Sensor3   0
#define WEIGHT_Sensor4   (-10)
#define WEIGHT_Sensor5   (-30)

//检测黑线时，光电对管模块输出电平是低电平时，就设置BLACK_Value为0
#define BLACK_Value  0

#define            BASIC_TIM_APBxClock_FUN     RCC_APB1PeriphClockCmd
#define            BASIC_TIM_CLK               RCC_APB1Periph_TIM3
#define            BASIC_TIM_Period            1000-1       //定时周期，单位us（当系统时钟为72M，分频因子为72时）
#define            BASIC_TIM_Prescaler         72-1           //分频因子  这里为71  分频数为71+1=72
#define						 BASIC_TIM									 TIM3          //定时器
#define            BASIC_TIM_IRQ               TIM3_IRQn      //定时器中断号

void Sensor_GPIO_Config(void);
void BlackLineCheck(void);
void LeftMotorSpeed(int speed);
void RightMotorSpeed(int speed);
void CarControl(void);
void BASIC_TIM_Init(void);
static void BASIC_TIM_NVIC_Config(void);
static void BASIC_TIM_Mode_Config(void);
void xunji(void);
void  TIM3_IRQHandler (void);

#endif

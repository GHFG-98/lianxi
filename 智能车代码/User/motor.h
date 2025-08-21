#ifndef __MOTO_H__
#define __MOTO_H__

#define            GENERAL_TIM                   TIM2
#define            GENERAL_TIM_APBxClock_FUN     RCC_APB1PeriphClockCmd
#define            GENERAL_TIM_CLK               RCC_APB1Periph_TIM2
#define            GENERAL_TIM_Period            1000
#define            GENERAL_TIM_Prescaler         71
 


//#define            AIN1_PORT          GPIOB
//#define            AIN1_PIN           GPIO_Pin_6
//#define            AIN2_PORT          GPIOB
//#define            AIN2_PIN           GPIO_Pin_7
//#define            BIN1_PORT          GPIOB
//#define            BIN1_PIN           GPIO_Pin_8
//#define            BIN2_PORT          GPIOB
//#define            BIN2_PIN           GPIO_Pin_9

// TIM1 输出比较通道1
#define            GENERAL_TIM_CH1_GPIO_CLK      RCC_APB2Periph_GPIOA
#define            GENERAL_TIM_CH1_PORT          GPIOA
#define            GENERAL_TIM_CH1_PIN           GPIO_Pin_0

// TIM2 输出比较通道2
#define            GENERAL_TIM_CH2_GPIO_CLK      RCC_APB2Periph_GPIOA
#define            GENERAL_TIM_CH2_PORT          GPIOA
#define            GENERAL_TIM_CH2_PIN           GPIO_Pin_1

// TIM3 输出比较通道3
#define            GENERAL_TIM_CH3_GPIO_CLK      RCC_APB2Periph_GPIOA
#define            GENERAL_TIM_CH3_PORT          GPIOA
#define            GENERAL_TIM_CH3_PIN           GPIO_Pin_2

// TIM4 输出比较通道4
#define            GENERAL_TIM_CH4_GPIO_CLK      RCC_APB2Periph_GPIOA
#define            GENERAL_TIM_CH4_PORT          GPIOA
#define            GENERAL_TIM_CH4_PIN           GPIO_Pin_3

void MOTO_Init(void);
void GENERAL_TIM_Init(void);
static void GENERAL_TIM_GPIO_Config(void);
static void GENERAL_TIM_Mode_Config(void);
static void T_TIM_GPIO_Config(void);
static void T_TIM_Mode_Config(void);
//void MOTO_Ctrl(void);
//void MOTO_Back_Ctrl(void);

#endif

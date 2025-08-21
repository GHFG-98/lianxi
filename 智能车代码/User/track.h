#ifndef __TRACK_H__
#define __TRACK_H__

// 输入通道1
#define            TRACK1_APBxClock_FUN     RCC_APB2PeriphClockCmd
#define            TRACK1_GPIO_CLK      RCC_APB2Periph_GPIOA
#define            TRACK1_PORT          GPIOA
#define            TRACK1_PIN           GPIO_Pin_9

// 输入通道2
#define            TRACK2_APBxClock_FUN     RCC_APB2PeriphClockCmd
#define            TRACK2_GPIO_CLK      RCC_APB2Periph_GPIOA
#define            TRACK2_PORT          GPIOA
#define            TRACK2_PIN           GPIO_Pin_10

// 输入通道3
#define            TRACK3_APBxClock_FUN     RCC_APB2PeriphClockCmd
#define            TRACK3_GPIO_CLK      RCC_APB2Periph_GPIOA
#define            TRACK3_PORT          GPIOA
#define            TRACK3_PIN           GPIO_Pin_11
// 输入通道4
#define            TRACK4_APBxClock_FUN     RCC_APB2PeriphClockCmd
#define            TRACK4_GPIO_CLK      RCC_APB2Periph_GPIOA
#define            TRACK4_PORT          GPIOA
#define            TRACK4_PIN           GPIO_Pin_12

int Track_Init(void);
void TRACK_GPIO_Config(void);

#endif

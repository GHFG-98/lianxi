#include "./HC595/HC595.h"

unsigned char Tab[] = {0xc0,0xcf,0xa4,0xb0,0x99,0x92,0x82, 0xf8,0x80,
							0x90, 0x88,0x83,0xc6,0xa1,0x86,0x8e,0xff,0x7f};//0 1 2 3 4 5 6 7 8 9 A B C D E F 灭 . //  共阳数码管
void HC595_Init(void)
{	
	HC595_GPIO_Config();	 
//示例
//	while(1)
//	{  
//	LOAD_ON;
//	LOAD_OFF;
//		delay10ms(5000);
//	HC595_Show(Tab[1]);
//	HC595_Show(Tab[16]);
//	HC595_Show(Tab[16]);
//	HC595_Show(Tab[16]);
//		LOAD_ON;
//	LOAD_OFF;
//		delay10ms(5000);
//	HC595_Show(Tab[16]);
//	HC595_Show(Tab[1]);
//	HC595_Show(Tab[16]);
//	HC595_Show(Tab[16]);
//			LOAD_ON;
//	LOAD_OFF;
//		delay10ms(5000);
//	HC595_Show(Tab[16]);
//	HC595_Show(Tab[16]);
//	HC595_Show(Tab[1]);
//	HC595_Show(Tab[16]);
//			LOAD_ON;
//	LOAD_OFF;
//		delay10ms(5000);
//	HC595_Show(Tab[16]);
//	HC595_Show(Tab[16]);
//	HC595_Show(Tab[16]);
//	HC595_Show(Tab[1]);
//	}
}
void HC595_Show(unsigned char out_data)
{
	unsigned char i,temp;
 	for(i=0;i<8;i++)
  	{
			CLK_OFF;
     	temp=out_data&0x80;
     	if(temp==0x80)
			{SDK_ON;}
        else SDK_OFF;    
     	out_data=out_data<<1;
     	CLK_ON;
	}
}
//void delay10ms(int temp)
//{
//	unsigned char i,j,t;
//	t=temp;
//	while(t!=0)
//    {
//		for(i=20;i>0;i--)
//       	for(j=248;j>0;j--);
//		t--;
//	}
//}
 /**
  * @brief  初始化控制HC595的IO
  * @param  无
  * @retval 无
  */
void HC595_GPIO_Config(void)
{		
		/*定义一个GPIO_InitTypeDef类型的结构体*/
		GPIO_InitTypeDef GPIO_InitStructure;

		/*开启HC595相关的GPIO外设时钟*/
		RCC_APB2PeriphClockCmd( LOAD_GPIO_CLK | CLK_GPIO_CLK | SDK_GPIO_CLK, ENABLE);
		/*选择要控制的GPIO引脚*/
		GPIO_InitStructure.GPIO_Pin = LOAD_GPIO_PIN;	

		/*设置引脚模式为通用推挽输出*/
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;   

		/*设置引脚速率为50MHz */   
		GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz; 

		/*调用库函数，初始化GPIO*/
		GPIO_Init(LOAD_GPIO_PORT, &GPIO_InitStructure);	
		
		/*选择要控制的GPIO引脚*/
		GPIO_InitStructure.GPIO_Pin = CLK_GPIO_PIN;

		/*调用库函数，初始化GPIO*/
		GPIO_Init(CLK_GPIO_PORT, &GPIO_InitStructure);
		
		/*选择要控制的GPIO引脚*/
		GPIO_InitStructure.GPIO_Pin = SDK_GPIO_PIN;

		/*调用库函数，初始化GPIOF*/
		GPIO_Init(SDK_GPIO_PORT, &GPIO_InitStructure);

		/* 关闭所有HC595灯	*/
		GPIO_SetBits(LOAD_GPIO_PORT, LOAD_GPIO_PIN);
		
		/* 关闭所有HC595灯	*/
		GPIO_SetBits(CLK_GPIO_PORT, CLK_GPIO_PIN);	 
    
    /* 关闭所有HC595灯	*/
		GPIO_SetBits(SDK_GPIO_PORT, SDK_GPIO_PIN);
}

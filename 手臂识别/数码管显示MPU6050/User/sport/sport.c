// 运动控制模块头文件
#include "./sport/sport.h"
// 数码管驱动头文件
#include "./HC595/HC595.h"
// 数码管显示编码表
extern unsigned char Tab[];
// 角度变化阈值
float angle_change=0.1;
// 运动状态初始值
int state_move=17;
// 数码管显示分解值
int state_move_ten=0,state_move_one=0,state_ten=0,state_one=0;
// 状态切换计数器
int piancha=0,piancha_num=30;
// 保持状态计数器
int baochi=0,baochi_num=10;
// 各角度状态计时器
int t1=0,t2=0,t3=0,t4=0,t5=0;
// 当前状态和旧状态
int state=0,state_old=0;
// 长按标志
int long_flag=0;
// 变化系数
int change_k=1000;
// 锁定状态标志
int state_lock=0,first_lock=0;

// 预设角度值
float angle1=45,angle2=-30,angle3=135,angle4=-135;
// 角度允许范围
float angle_range=5;
// 临时存储变量
float jicun=0,jicun2=0,jicun3=0,jicun4=0;
// 角度变化量
float text=0,text2=0,text3=0,text4=0;
/**
 * 运动控制主函数
 * @param front 前倾角度
 * @param side 侧倾角度
 * @param vertical 垂直角度
 * @param afront 前倾加速度
 * @param aside 侧倾加速度
 * @param avertical 垂直加速度
 * @param gyrox X轴角速度
 * @param gyroy Y轴角速度
 * @param gyroz Z轴角速度
 */
/**
 * 运动控制主函数
 * @param front 前倾角度
 * @param side 侧倾角度
 * @param vertical 垂直角度
 * @param afront 前倾加速度
 * @param aside 侧倾加速度
 * @param avertical 垂直加速度
 * @param gyrox X轴角速度
 * @param gyroy Y轴角速度
 * @param gyroz Z轴角速度
 */
void sport( float front,float side,float vertical, short afront,short aside,short avertical,short gyrox,short gyroy,short gyroz)
{						 
    // 计算前倾角度变化量
	text=(front-jicun); 
//	text2=(side-jicun2); // 计算侧倾角度变化量 (已注释)
////	text3=(vertical-jicun3); // 计算垂直角度变化量 (已注释)
//	text4=(afront-jicun4); // 计算前倾加速度变化量 (已注释)
    // 更新前倾角度的上一时刻值
	jicun=front;
//	jicun2=side; // 更新侧倾角度的上一时刻值 (已注释)
//	jicun3=vertical; // 更新垂直角度的上一时刻值 (已注释)
//	jicun4=afront; // 更新前倾加速度的上一时刻值 (已注释)
	// 判断是否进入第一个预设角度范围 (angle1)
	if(front>(angle1-angle_range)&&front<(angle1+angle_range))
	{   
		// 此处条件恒为真，可以简化
		if(1)
		{
            // 计时器t1自增
			t1++;
            // 当t1达到5时，根据角度变化方向设置状态值
			while(t1==5)
			{
				if(text>=0) // 角度增加
				{
					state=20;
				}
				else // 角度减小
				{
					state=22;
				}
                // 重置计时器t1
				t1=0;
			}
		}  
	}
    // 判断是否进入第二个预设角度范围 (angle2)
	else if(front>(angle2-angle_range)&&front<(angle2+angle_range))
	{
            // 同时判断侧倾角度是否超出阈值
			if((side<-6)||(side>6))
			{
                // 计时器t2自增
				t2++;
                // 当t2达到5时，根据角度变化方向设置状态值，并锁定状态
				while(t2==5)
			{
				if(text>=0) // 角度增加
				{
					state=33;
                    // 如果尚未锁定状态，则锁定当前状态
					if(first_lock!=1)
					{
					first_lock=1;
					state_lock=state;
					}
				}
				else // 角度减小
				{
					state=30;
                    // 如果尚未锁定状态，则锁定当前状态
					if(first_lock!=1)
					{
					first_lock=1;
					state_lock=state;
					}
				}
                // 重置计时器t2
				t2=0;
				}
			}
	}
    // 判断是否进入第三个预设角度范围 (angle3)
	else if(front>(angle3-angle_range)&&front<(angle3+angle_range))
	{   
            // 计时器t3自增
			t3++;
            // 当t3达到10时，如果角度增加，则设置状态值，并锁定状态
			while(t3==10)
		{
			if(text>=0) // 角度增加
			{
				state=33;
                // 如果尚未锁定状态，则锁定当前状态
				if(first_lock!=1)
					{
					first_lock=1;
					state_lock=state;
					}
			}
            // 重置计时器t3
			t3=0;
		}
   }
    // 判断是否进入第四个预设角度范围 (angle4)
	else if(front>(angle4-angle_range)&&front<(angle4+angle_range))
	{
        // 同时判断侧倾角度是否超出阈值
		if((side<-6)||(side>6))
		{
            // 计时器t4自增
			t4++;
            // 当t4达到5时，根据角度变化方向设置状态值
			while(t4==5)
			{
				if(text>=0) // 角度增加
				{
					state=40;
				}
				else // 角度减小
				{
					state=44;
				}
                // 重置计时器t4
				t4=0;
			}
		}
//		else // 其他侧倾情况 (已注释)
//		{
//			t5++;
//				while(t5==10)
//			{
//				if(text>=0)
//				{
//					state=40;
//				}
//				else
//				{
//					state=44;
//				}
//				t5=0;
//			}
//		}
	}
	else if(front>(angle2-angle_range)&&front<(angle2+angle_range))
	{
			if((side<-6)||(side>6))
			{
				t2++;
				while(t2==5)
			{
				if(text>=0)
				{
					state=33;
					if(first_lock!=1)
					{
					first_lock=1;
					state_lock=state;
					}
				}
				else
				{
					state=30;
					if(first_lock!=1)
					{
					first_lock=1;
					state_lock=state;
					}
				}
				t2=0;
				}
			}
	}
	else if(front>(angle3-angle_range)&&front<(angle3+angle_range))
	{   
			t3++;
			while(t3==10)
		{
			if(text>=0)
			{
				state=33;
				if(first_lock!=1)
					{
					first_lock=1;
					state_lock=state;
					}
			}
			t3=0;
		}
   }
	else if(front>(angle4-angle_range)&&front<(angle4+angle_range))
	{
		if((side<-6)||(side>6))
		{
				t4++;
				while(t4==5)
			{
				if(text>=0)
				{
					state=40;
				}
				else
				{
					state=44;
				}
				t4=0;
			}
		}
//		else
//		{
//			t5++;
//				while(t5==10)
//			{
//				if(text>=0)
//				{
//					state=40;
//				}
//				else
//				{
//					state=44;
//				}
//				t5=0;
//			}
//		}
	}
	// 判断角度变化是否在阈值内，用于判断是否保持静止
	if(text<angle_change&&text>(-angle_change)&&(text2<angle_change&&text2>-angle_change)&&(text3<angle_change&&text3>-angle_change))
		{
            // 保持状态计数器自增
			baochi++;
            // 如果保持计数器超过阈值，则认为进入静止状态
			if(baochi>baochi_num)
						{
                            // 设置运动状态为静止 (11)
							state_move=11;
                            // 重置当前状态
							state=0;
                            // 解除状态锁定
							first_lock=0;
						}
		}
		else // 如果角度变化超出阈值，则认为在运动中
		{
            // 重置保持状态计数器
			baochi=0;
            // 设置运动状态为运动 (10)
			state_move=10;
		}

//	if(state!=state_old) // 状态切换检测逻辑 (已注释)
//					{
//						piancha++;
//					}
//	if(piancha>piancha_num)
//					{
//						state_old=state;
//						piancha=0;
//					}	
		
		// 如果状态已锁定
		if(first_lock==1)
		{
        // 将当前状态设置为锁定的状态
		state=state_lock;
        // 分解运动状态和当前状态用于数码管显示
		state_move_ten=state_move/10;
		state_move_one=state_move-state_move_ten*10;		
		state_ten=state/10;
		state_one=state-state_ten*10;
        // 数码管锁存使能
		LOAD_ON;
		LOAD_OFF;
        // 显示状态 (重复显示两次，原因待查)
		HC595_Show(Tab[state_one]);
		HC595_Show(Tab[state_ten]);
		HC595_Show(Tab[state_move_one]);
		HC595_Show(Tab[state_move_ten]);
		HC595_Show(Tab[state_one]);
		HC595_Show(Tab[state_ten]);
		HC595_Show(Tab[state_move_one]);
		HC595_Show(Tab[state_move_ten]);	
		}
		else // 如果状态未锁定
		{
        // 分解运动状态和当前状态用于数码管显示
		state_move_ten=state_move/10;
		state_move_one=state_move-state_move_ten*10;		
		state_ten=state/10;
		state_one=state-state_ten*10;
        // 数码管锁存使能
		LOAD_ON;
		LOAD_OFF;
        // 显示状态 (重复显示两次，原因待查)
		HC595_Show(Tab[state_one]);
		HC595_Show(Tab[state_ten]);
		HC595_Show(Tab[state_move_one]);
		HC595_Show(Tab[state_move_ten]);
		HC595_Show(Tab[state_one]);
		HC595_Show(Tab[state_ten]);
		HC595_Show(Tab[state_move_one]);
		HC595_Show(Tab[state_move_ten]);
		}
	}

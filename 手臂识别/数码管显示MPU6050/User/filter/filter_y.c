#include "./filter/filter.h"

float K1_Y =0.02; 
float angle_Y;//, angle_Y_dot; 	
float Q_angle_Y=0.001;// 过程噪声的协方差
float Q_Gyro_Y=0.003;//0.003 过程噪声的协方差 过程噪声的协方差为一个一行两列矩阵
float R_angle_Y=0.5;// 测量噪声的协方差 既测量偏差
float dt_Y=0.045;//                 
char  C_0_Y = 1;
float Q_bias_Y, angle_Y_err;
float PCt_0_Y, PCt_1_Y, E_Y;
float K_0_Y, K_1_Y, t_0_Y, t_1_Y;
float Pdot_Y[4] ={0,0,0,0};
float PP_Y[2][2] = { { 1, 0 },{ 0, 1 } };
struct data py; 
struct data Kalman_Filter_Y(float Accel_Y,float Gyro_Y)		
{
	py.angle+=(Gyro_Y - Q_bias_Y) * dt_Y; //先验估计
	Pdot_Y[0]=Q_angle_Y - PP_Y[0][1] - PP_Y[1][0]; // Pk-先验估计误差协方差的微分

	Pdot_Y[1]=-PP_Y[1][1];
	Pdot_Y[2]=-PP_Y[1][1];
	Pdot_Y[3]=Q_Gyro_Y;
	PP_Y[0][0] += Pdot_Y[0] * dt_Y;   // Pk-先验估计误差协方差微分的积分
	PP_Y[0][1] += Pdot_Y[1] * dt_Y;   // =先验估计误差协方差
	PP_Y[1][0] += Pdot_Y[2] * dt_Y;
	PP_Y[1][1] += Pdot_Y[3] * dt_Y;
		
	angle_Y_err = Accel_Y - py.angle;	//zk-先验估计
	
	PCt_0_Y = C_0_Y * PP_Y[0][0];
	PCt_1_Y = C_0_Y * PP_Y[1][0];
	
	E_Y = R_angle_Y + C_0_Y * PCt_0_Y;
	
	K_0_Y = PCt_0_Y / E_Y;
	K_1_Y = PCt_1_Y / E_Y;
	
	t_0_Y = PCt_0_Y;
	t_1_Y = C_0_Y * PP_Y[0][1];

	PP_Y[0][0] -= K_0_Y * t_0_Y;		 //后验估计误差协方差
	PP_Y[0][1] -= K_0_Y * t_1_Y;
	PP_Y[1][0] -= K_1_Y * t_0_Y;
	PP_Y[1][1] -= K_1_Y * t_1_Y;
		
	py.angle	+= K_0_Y * angle_Y_err;	 //后验估计
	Q_bias_Y	+= K_1_Y * angle_Y_err;	 //后验估计
	py.angle_dot   = Gyro_Y - Q_bias_Y;	 //输出值(后验估计)的微分=角速度
	return py;
}
float Yijielvbo_Y(float angle_Y_m, float Gyro_Y_m)
{
   angle_Y = K1_Y * angle_Y_m+ (1-K1_Y) * (angle_Y + Gyro_Y_m * 0.005);
	return angle_Y;
}

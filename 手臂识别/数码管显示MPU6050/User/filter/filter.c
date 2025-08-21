#include "./filter/filter.h"

float K1_X =0.02; 
float angle_X;//, angle_X_dot; 	
float Q_angle_X=0.001;// ����������Э����
float Q_Gyro_X=0.003;//0.003 ����������Э���� ����������Э����Ϊһ��һ�����о���
float R_angle_X=0.5;// ����������Э���� �Ȳ���ƫ��
float dt_X=0.045;//                 
char  C_0_X = 1;
float Q_bias_X, angle_X_err;
float PCt_0_X, PCt_1_X, E_X;
float K_0_X, K_1_X, t_0_X, t_1_X;
float Pdot_X[4] ={0,0,0,0};
float PP_X[2][2] = { { 1, 0 },{ 0, 1 } };
struct data px; 
struct data Kalman_Filter_X(float Accel_X,float Gyro_X)		
{
	// 1. 预测阶段
	px.angle+=(Gyro_X - Q_bias_X) * dt_X; // 角度预测值 = 上一时刻角度 + (角速度 - 角速度偏差) * 时间间隔

	// 2. 协方差矩阵预测
	Pdot_X[0]=Q_angle_X - PP_X[0][1] - PP_X[1][0]; // Pk-协方差矩阵的微分
	Pdot_X[1]=-PP_X[1][1];
	Pdot_X[2]=-PP_X[1][1];
	Pdot_X[3]=Q_Gyro_X;
	PP_X[0][0] += Pdot_X[0] * dt_X;   // 更新协方差矩阵P00
	PP_X[0][1] += Pdot_X[1] * dt_X;   // 更新协方差矩阵P01
	PP_X[1][0] += Pdot_X[2] * dt_X;   // 更新协方差矩阵P10
	PP_X[1][1] += Pdot_X[3] * dt_X;   // 更新协方差矩阵P11
		
	// 3. 计算测量误差
	angle_X_err = Accel_X - px.angle;	// 测量误差 = 加速度计测量值 - 预测角度
	
	// 4. 计算卡尔曼增益
	PCt_0_X = C_0_X * PP_X[0][0];
	PCt_1_X = C_0_X * PP_X[1][0];
	E_X = R_angle_X + C_0_X * PCt_0_X; // 测量误差协方差
	K_0_X = PCt_0_X / E_X;             // 卡尔曼增益K0
	K_1_X = PCt_1_X / E_X;             // 卡尔曼增益K1
	
	// 5. 更新协方差矩阵
	t_0_X = PCt_0_X;
	t_1_X = C_0_X * PP_X[0][1];
	PP_X[0][0] -= K_0_X * t_0_X;		 // 更新P00
	PP_X[0][1] -= K_0_X * t_1_X;		 // 更新P01
	PP_X[1][0] -= K_1_X * t_0_X;		 // 更新P10
	PP_X[1][1] -= K_1_X * t_1_X;		 // 更新P11
		
	// 6. 状态更新
	px.angle+= K_0_X * angle_X_err;	 // 更新角度估计值
	Q_bias_X	+= K_1_X * angle_X_err;	 // 更新角速度偏差
	px.angle_dot   = Gyro_X - Q_bias_X;	 // 计算角速度输出
	return px;
}
float Yijielvbo_X(float angle_X_m, float Gyro_X_m)
{
   angle_X = K1_X * angle_X_m+ (1-K1_X) * (angle_X + Gyro_X_m * 0.005);
	return angle_X;
}

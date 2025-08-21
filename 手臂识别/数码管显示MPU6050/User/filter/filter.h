#ifndef __FILTER_H
#define	__FILTER_H
#define PI 3.14159265
struct data{
	float angle,angle_dot; 
};
//extern struct data data_x;
//extern struct data data_y;
//extern struct data data_z;
//extern struct data p; 
//extern struct data py; 
struct data Kalman_Filter_X(float Accel,float Gyro);	
float Yijielvbo_X(float angle_m, float gyro_m);
struct data Kalman_Filter_Y(float Accel,float Gyro);	
float Yijielvbo_Y(float angle_m, float gyro_m);
struct data Kalman_Filter_Z(float Accel,float Gyro);	
float Yijielvbo_Z(float angle_m, float gyro_m);
#endif		

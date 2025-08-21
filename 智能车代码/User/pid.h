#ifndef __PID_H__
#define __PID_H__




struct _pid{
float SetSpeed; 
float ActualSpeed; 
float err;
float err_last; 
float Kp,Ki,Kd; 
float voltage;
float integral;
}pid;




#endif
#include "pid.h"
#include "MPU6050.h"

extern float Pitch,Roll,Yaw;
static float err=0;			//本次的误差

static float P=-100;			//参数·P

static float D=1;	 		//参数D
 


float a_m=0.0;				//输出值

float aim_pitch=5.0;	//目标俯仰角：0°

float last_a_m,last_gyro;

float pid_control(float PITCH)
 {	 
	 if(gyro[1]-last_gyro>10000.0||gyro[1]-last_gyro<=-10000.0)//滤除传感器的错误数据
		 return last_a_m;
	 
		err=(aim_pitch - Pitch);		//更新本次误差
	 
		
		a_m=P*err-D*(float)gyro[1]; //位置式PID的公式


		a_m = a_m<2000?a_m:2000;	//对输出值进行限幅
		a_m = a_m>-2000?a_m:-2000;
		last_a_m=a_m;
		last_gyro=gyro[1];
	 
	 
	 return a_m;				//输出a_m
 }
 

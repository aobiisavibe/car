#include "motor.h"
#define ax 0.3
#define bx 0.7

// 死区补偿值：PWM低于此值电机不会转，正反转通常不同，需实测
#define DEAD_ZONE_POS  500
#define DEAD_ZONE_NEG  500
int pid_out=0;
void go(int pid_out1,int pid_out2)
{
	pid_out=bx*pid_out1+ax*pid_out2;

	if(pid_out >= 0)
	{
		pid_out += DEAD_ZONE_POS;
		if(pid_out > 3000) pid_out = 3000;

		TIM_SetCompare1(TIM4,pid_out);
		TIM_SetCompare2(TIM4,0);
		TIM_SetCompare3(TIM4,pid_out);
		TIM_SetCompare4(TIM4,0);
	}
	else
	{
		pid_out = -pid_out + DEAD_ZONE_NEG;
		if(pid_out > 3000) pid_out = 3000;

		TIM_SetCompare1(TIM4,0);
		TIM_SetCompare2(TIM4,pid_out);
		TIM_SetCompare3(TIM4,0);
		TIM_SetCompare4(TIM4,pid_out);
	}
}


void motor_test(void)
{
	TIM_SetCompare1(TIM4,1000);
	TIM_SetCompare2(TIM4,0);
}

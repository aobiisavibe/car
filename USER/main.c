#include "led.h"
#include "delay.h"
#include "sys.h"
#include "pwm.h"
#include "tim.h"
#include "encode.h"
#include "motor.h"
#include "mpu6050.h"

int main(void)
{	
	uart_init(115200);
	delay_init();
	IIC_Init();
	MPU6050_initialize();     //=====MPU6050初始化	
	DMP_Init();
	LED_Init();//123
	TIM4_PWM_Init(3000-1,0); //PWM频率为24KHz 0.00004167s
	
	delay_ms(500);//定时器初始化不能挨在一起，会导致初始化不完全
	
	TIM2_ENCODE_Init();	
	delay_ms(500);
	TIM3_ENCODE_Init();	
	delay_ms(500);
	
	TIM1_Init(1000-1,72-1); //1ms一次定时器中断，多线程任务
	
	while(1)     
	{
		delay_ms(1000);
	}
}

 

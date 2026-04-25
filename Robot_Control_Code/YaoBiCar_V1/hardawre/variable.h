#ifndef __VARIABLE_H_
#define __VARIABLE_H_

#include "tim.h"
#include "gpio.h"
#include "usart.h"
#include "stdio.h"
#include "string.h"
#include "delay.h"
#include "Motor.h"
#include "RudderDesk.h"
#include "G431_RBT6_OLED.h"

extern int16_t F1_Encoder_Value;
extern int16_t F2_Encoder_Value;
extern int16_t M1_Encoder_Value;
extern int16_t M2_Encoder_Value;
extern int16_t B1_Encoder_Value;
extern int16_t B2_Encoder_Value;


extern PID F1_PID;
extern PID F2_PID;
extern PID M1_PID;
extern PID M2_PID;
extern PID B1_PID;
extern PID B2_PID;




extern float Wheel_shudu;
extern uint8_t PID_Flag;
extern uint8_t RudderDesk_Blue_Flag;
extern uint8_t Motor_Blue_Flag;

#endif

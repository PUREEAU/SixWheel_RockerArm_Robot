#ifndef __MOTOR_H
#define __MOTOR_H
#include "stm32g4xx.h"                  // Device header

void Control_Wheel_Direction(int8_t F1,int8_t F2,int8_t M1,int8_t M2,int8_t B1,int8_t B2);
void Wheel_Velocity_Change(int16_t F1_Vel,int16_t F2_Vel,int16_t M1_Vel,int16_t M2_Vel,int16_t B1_Vel,int16_t B2_Vel);
void Motor_Off(void);
void Motor_Advance_On(void);
void Motor_BackOff_On(void);

void Get_F1_Encoders(uint16_t GPIO_Pin);
void Get_F2_Encoders(uint16_t GPIO_Pin);
void Get_M1_Encoders(uint16_t GPIO_Pin);
void Get_M2_Encoders(uint16_t GPIO_Pin);
void Get_B1_Encoders(uint16_t GPIO_Pin);
void Get_B2_Encoders(uint16_t GPIO_Pin);



typedef struct
{
    float Target_Val;
    float Error;
    float LastError,Two_LastError;
    float PrevError;
    float Kp,Ki,Kd;
    float Integral;
    float Output_Val;
}PID;



void  PID_param_init(void);



#endif

#ifndef __VARIABLE_H_
#define __VARIABLE_H_

#include "tim.h"
#include "gpio.h"
#include "usart.h"

#include "stdio.h"
#include "string.h"


#include "RudderDesk.h"
#include "BlueTooth.h"
#include "RS_PID.h"
#include "My_CAN.h"
#include "RS_PID.h"
#include "fashion_star_uart_servo.h"


extern float Wheel_shudu;
extern uint8_t PID_Flag;
extern uint8_t RudderDesk_Blue_Flag;
extern uint8_t Motor_Blue_Flag;

extern pid_type_def F1_motor_pid,F2_motor_pid,M1_motor_pid,M2_motor_pid,B1_motor_pid,B2_motor_pid;//声明PID数据结构体

extern const Motor_Measure_Data *F1_Motordata;//声明电机结构体指针
extern const Motor_Measure_Data *F2_Motordata;//声明电机结构体指针
extern const Motor_Measure_Data *M1_Motordata;//声明电机结构体指针
extern const Motor_Measure_Data *M2_Motordata;//声明电机结构体指针
extern const Motor_Measure_Data *B1_Motordata;
extern const Motor_Measure_Data *B2_Motordata;
extern int Wheel_F1 , Wheel_F2 , Wheel_M1 , Wheel_M2 ,Wheel_B1 , Wheel_B2 ;
extern float Setspeed_F1 , Setspeed_F2 , Setspeed_M1 , Setspeed_M2 , Setspeed_B1 , Setspeed_B2;

extern const float PID[3];

/////////
/*      RudderDesk      */
extern uint16_t RD_F1_Data,RD_F2_Data,RD_M1_Data,RD_M2_Data,RD_B1_Data,RD_B2_Data;


extern uint8_t ucTemp2;
extern Usart_DataTypeDef* servoUsart;
extern uint8_t servoId ;
extern FSUS_STATUS statusCode;
extern uint16_t power ;
extern uint8_t wait ;
extern float curAngle ;
extern uint16_t interval ;

extern uint8_t Demo_Flag;

#endif

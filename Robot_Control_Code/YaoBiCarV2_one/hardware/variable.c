#include "variable.h"


uint8_t PID_Flag=0;
uint8_t Motor_Blue_Flag=0;
uint8_t RudderDesk_Blue_Flag=0;

float Wheel_shudu;
uint8_t Demo_Flag = 0;


////////////////
/*      Motor / MY_CAN      */
const Motor_Measure_Data *F1_Motordata;//声明电机结构体指针
const Motor_Measure_Data *F2_Motordata;//声明电机结构体指针
const Motor_Measure_Data *M1_Motordata;//声明电机结构体指针
const Motor_Measure_Data *M2_Motordata;//声明电机结构体指针
const Motor_Measure_Data *B1_Motordata;
const Motor_Measure_Data *B2_Motordata;

int Wheel_F1 = 110;//输出轴轮子速度
int Wheel_F2 = 110;
int Wheel_M1 = 110;
int Wheel_M2 = 110;
int Wheel_B1 = 110;
int Wheel_B2 = 110;

float Setspeed_F1 = 0;//转子速度
float Setspeed_F2 = 0;
float Setspeed_M1 = 0;
float Setspeed_M2 = 0;
float Setspeed_B1 = 0;
float Setspeed_B2 = 0;

const float PID[3]={5,0.1,2};

/*      RudderDesk      */
uint16_t    RD_F1_Data = 1500,RD_F2_Data = 1500,
            RD_M1_Data = 1500,RD_M2_Data = 1500,
            RD_B1_Data = 1500,RD_B2_Data = 1500;

uint8_t ucTemp2;
Usart_DataTypeDef* servoUsart = &usart6;
uint8_t servoId = 0;
FSUS_STATUS statusCode;
uint16_t power = 100;
uint8_t wait = 0;
float curAngle = 0;
uint16_t interval = 10;




#ifndef __head_H
#define __head_H

#include "main.h"
#include "fashion_star_uart_servo.h"
#include "ring_buffer.h"
#include "tim.h"
#include "usart.h"
#include "Tick.h"
#include "math.h"
#include "fun.h"
#include "stdio.h"
extern uint8_t ucTemp2;
extern Usart_DataTypeDef* servoUsart;
extern uint8_t servoId ;
extern FSUS_STATUS statusCode;
extern uint16_t power ;
extern uint8_t wait ;
extern float curAngle ;
extern uint16_t interval ;




#endif

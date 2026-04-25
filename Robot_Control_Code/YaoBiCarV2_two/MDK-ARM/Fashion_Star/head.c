#include "head.h"

uint8_t ucTemp2;
Usart_DataTypeDef* servoUsart = &usart1;
uint8_t servoId = 0;
FSUS_STATUS statusCode;
uint16_t power = 100;
uint8_t wait = 0;
float curAngle = 0;
uint16_t interval = 10;





#include "fun.h"

void yuntai_test()
{
	FSUS_SetServoAngle(servoUsart, 0 , 0, 200, power, wait);
      FSUS_SetServoAngle(servoUsart, 1 , 5, 200, power, wait);
      Tick_DelayMs(interval);
      for(int i = 10;i>=0;i--){
          double angle = (3.14159 / 2) * i / 10;
          float value = 5 * cos(angle);
          float value2 = 5 * sin(angle);
          FSUS_SetServoAngle(servoUsart, 0, value, 20,power,wait);
          FSUS_SetServoAngle(servoUsart, 1, value2, 20, power, wait);
          Tick_DelayMs(20);
      }
      for(int i = 0;i <= 10;i++){
          double angle = (3.14159 / 2) * i / 10;
          float value = 5 * cos(angle);
          float value2 = 5 * sin(angle);
          FSUS_SetServoAngle(servoUsart, 0, value, 20,power,wait);
          FSUS_SetServoAngle(servoUsart, 1, -value2, 20, power, wait);
          Tick_DelayMs(20);
      }
      for(int i = 0;i >=0 ;i++){
          double angle = (3.14159 / 2) * i / 10;
          float value = 5 * cos(angle);
          float value2 = 5 * sin(angle);
          FSUS_SetServoAngle(servoUsart, 0, -value, 20,power,wait);
          FSUS_SetServoAngle(servoUsart, 1, value2, 20, power, wait);
          Tick_DelayMs(20);
      }
      for(int i = 0;i <= 10;i++){
          double angle = (3.14159 / 2) * i / 10;
          float value = 5 * cos(angle);
          float value2 = 5 * sin(angle);
          FSUS_SetServoAngle(servoUsart, 0, value, 20,power,wait);
          FSUS_SetServoAngle(servoUsart, 1, value2, 20, power, wait);
          Tick_DelayMs(20);

      }
}




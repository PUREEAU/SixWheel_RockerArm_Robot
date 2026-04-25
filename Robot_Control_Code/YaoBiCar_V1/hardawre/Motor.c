#include "stm32g4xx.h"                  // Device header
#include "variable.h"
#include "Motor.h"

PID F1_PID;
PID F2_PID;
PID M1_PID;
PID M2_PID;
PID B1_PID;
PID B2_PID;

int16_t Get_F1_Encoder_Value=0;
int16_t Get_F2_Encoder_Value=0;
int16_t Get_M1_Encoder_Value=0;
int16_t Get_M2_Encoder_Value=0;
int16_t Get_B1_Encoder_Value=0;
int16_t Get_B2_Encoder_Value=0;

void Wheel_Velocity_Change(int16_t F1_Vel,int16_t F2_Vel,int16_t M1_Vel,int16_t M2_Vel,int16_t B1_Vel,int16_t B2_Vel)
{
    
    F1_PID.Target_Val=F1_Vel;
    F2_PID.Target_Val=F2_Vel;
    
    M1_PID.Target_Val=M1_Vel;
    M2_PID.Target_Val=M2_Vel;
    
    B1_PID.Target_Val=B1_Vel;
    B2_PID.Target_Val=B2_Vel;
    
}
void Control_Wheel_Direction(int8_t F1,int8_t F2,int8_t M1,int8_t M2,int8_t B1,int8_t B2)
{
    //左前电机
    if(F1 == 1)
    {
        HAL_GPIO_WritePin(GPIOC,GPIO_PIN_6,GPIO_PIN_SET);
        HAL_GPIO_WritePin(GPIOC,GPIO_PIN_7,GPIO_PIN_RESET);
    }
    else if(F1 == -1)
    {
        HAL_GPIO_WritePin(GPIOC,GPIO_PIN_6,GPIO_PIN_RESET);
        HAL_GPIO_WritePin(GPIOC,GPIO_PIN_7,GPIO_PIN_SET);
    }
    else 
    {
        HAL_GPIO_WritePin(GPIOC,GPIO_PIN_6,GPIO_PIN_RESET);
        HAL_GPIO_WritePin(GPIOC,GPIO_PIN_7,GPIO_PIN_RESET);
    }
    
    //右前电机
    if(F2 == 1)
    {
        HAL_GPIO_WritePin(GPIOC,GPIO_PIN_9,GPIO_PIN_SET);
        HAL_GPIO_WritePin(GPIOC,GPIO_PIN_8,GPIO_PIN_RESET);
    }
    else if(F2 == -1)
    {
        HAL_GPIO_WritePin(GPIOC,GPIO_PIN_9,GPIO_PIN_RESET);
        HAL_GPIO_WritePin(GPIOC,GPIO_PIN_8,GPIO_PIN_SET);
    }
    else
    {
        HAL_GPIO_WritePin(GPIOC,GPIO_PIN_9,GPIO_PIN_RESET);
        HAL_GPIO_WritePin(GPIOC,GPIO_PIN_8,GPIO_PIN_RESET);
    }
    
    //左中电机
    if(M1 == 1)
    {
        HAL_GPIO_WritePin(GPIOB,GPIO_PIN_12,GPIO_PIN_SET);
        HAL_GPIO_WritePin(GPIOB,GPIO_PIN_13,GPIO_PIN_RESET);
    }
    else if(M1 == -1)
    {
        HAL_GPIO_WritePin(GPIOB,GPIO_PIN_12,GPIO_PIN_RESET);
        HAL_GPIO_WritePin(GPIOB,GPIO_PIN_13,GPIO_PIN_SET);
    }
    else
    {
        HAL_GPIO_WritePin(GPIOB,GPIO_PIN_12,GPIO_PIN_RESET);
        HAL_GPIO_WritePin(GPIOB,GPIO_PIN_13,GPIO_PIN_RESET);
    }
    //右中电机
    if(M2 == 1)
    {
        HAL_GPIO_WritePin(GPIOB,GPIO_PIN_15,GPIO_PIN_SET);
        HAL_GPIO_WritePin(GPIOB,GPIO_PIN_14,GPIO_PIN_RESET);
    }
    else if(M2 == -1)
    {
        HAL_GPIO_WritePin(GPIOB,GPIO_PIN_15,GPIO_PIN_RESET);
        HAL_GPIO_WritePin(GPIOB,GPIO_PIN_14,GPIO_PIN_SET);
    }
    else
    {
        HAL_GPIO_WritePin(GPIOB,GPIO_PIN_15,GPIO_PIN_RESET);
        HAL_GPIO_WritePin(GPIOB,GPIO_PIN_14,GPIO_PIN_RESET);
    }
    //左后电机

    if(B1 == 1)
    {
        HAL_GPIO_WritePin(GPIOD,GPIO_PIN_2,GPIO_PIN_SET);
        HAL_GPIO_WritePin(GPIOB,GPIO_PIN_2,GPIO_PIN_RESET);
    }
    else if(B1 == -1)
    {
        HAL_GPIO_WritePin(GPIOD,GPIO_PIN_2,GPIO_PIN_RESET);
        HAL_GPIO_WritePin(GPIOB,GPIO_PIN_2,GPIO_PIN_SET);
    }
    else
    {
        HAL_GPIO_WritePin(GPIOB,GPIO_PIN_2,GPIO_PIN_RESET);
        HAL_GPIO_WritePin(GPIOD,GPIO_PIN_2,GPIO_PIN_RESET);
    }
    
    //右后电机
    if(B2 == 1)
    {
        HAL_GPIO_WritePin(GPIOC,GPIO_PIN_5,GPIO_PIN_SET);
        HAL_GPIO_WritePin(GPIOC,GPIO_PIN_15,GPIO_PIN_RESET);
    }
    else if(B2 == -1)
    {
        HAL_GPIO_WritePin(GPIOC,GPIO_PIN_5,GPIO_PIN_RESET);
        HAL_GPIO_WritePin(GPIOC,GPIO_PIN_15,GPIO_PIN_SET);
    }
    else
    {
        HAL_GPIO_WritePin(GPIOC,GPIO_PIN_5,GPIO_PIN_RESET);
        HAL_GPIO_WritePin(GPIOC,GPIO_PIN_15,GPIO_PIN_RESET);
    }
    
}

void Motor_Advance_On(void)
{
    
    HAL_TIM_Base_Start_IT(&htim17);     //开启编码器定时器
    HAL_TIM_PWM_Start(&htim2,TIM_CHANNEL_1);//开启电机PWM输出
    HAL_TIM_PWM_Start(&htim2,TIM_CHANNEL_2);
    HAL_TIM_PWM_Start(&htim2,TIM_CHANNEL_3);
    HAL_TIM_PWM_Start(&htim2,TIM_CHANNEL_4);
    HAL_TIM_PWM_Start(&htim15,TIM_CHANNEL_1);
    HAL_TIM_PWM_Start(&htim15,TIM_CHANNEL_2);
//    F1_PID.Target_Val=150;
//    M1_PID.Target_Val=150;
//    B1_PID.Target_Val=150;
//    
//    F2_PID.Target_Val=150;
//    M2_PID.Target_Val=150;
//    B2_PID.Target_Val=150;
//    Control_Wheel_Direction(1,0,0,0,0,0);
    
}


void Motor_BackOff_On(void)
{
    
    HAL_TIM_Base_Start_IT(&htim17);     //开启编码器定时器
    HAL_TIM_PWM_Start(&htim2,TIM_CHANNEL_1);//开启电机PWM输出
    HAL_TIM_PWM_Start(&htim2,TIM_CHANNEL_2);
    HAL_TIM_PWM_Start(&htim2,TIM_CHANNEL_3);
    HAL_TIM_PWM_Start(&htim2,TIM_CHANNEL_4);
    HAL_TIM_PWM_Start(&htim15,TIM_CHANNEL_1);
    HAL_TIM_PWM_Start(&htim15,TIM_CHANNEL_2);
//    F1_PID.Target_Val=-150;
//    M1_PID.Target_Val=-150;
//    B1_PID.Target_Val=-150;
//    
//    F2_PID.Target_Val=-150;
//    M2_PID.Target_Val=-150;
//    B2_PID.Target_Val=-150;
//    Control_Wheel_Direction(-1,0,0,0,0,0);
    
}

void Motor_Off(void)
{
    
    HAL_TIM_Base_Start_IT(&htim17);
    HAL_TIM_PWM_Stop(&htim2,TIM_CHANNEL_1);
    HAL_TIM_PWM_Stop(&htim2,TIM_CHANNEL_2);
    HAL_TIM_PWM_Stop(&htim2,TIM_CHANNEL_3);
    HAL_TIM_PWM_Stop(&htim2,TIM_CHANNEL_4);
    HAL_TIM_PWM_Stop(&htim15,TIM_CHANNEL_1);
    HAL_TIM_PWM_Stop(&htim15,TIM_CHANNEL_2);
    
    Control_Wheel_Direction(0,0,0,0,0,0);
    
}

//
//
void PID_param_init(void)
{
    
//    F1_PID.Target_Val=0.0;
//    F1_PID.Output_Val=0.0;
//    F1_PID.Error=0.0;
//    F1_PID.LastError=0.0;
//    F1_PID.Two_LastError = 0.0;
//    F1_PID.Integral=0.0;
    F1_PID.Kp = 43.0;
    F1_PID.Ki = 3.0;
    F1_PID.Kd = -0.0;
    
    F2_PID.Kp = 38.0;
    F2_PID.Ki = 3.0;
    F2_PID.Kd = -1.5;
    
    M1_PID.Kp = 35;
    M1_PID.Ki = 3.0;
    M1_PID.Kd = -1.2;
    
    M2_PID.Kp = 35;
    M2_PID.Ki = 3.0;
    M2_PID.Kd = -1.5;
    
    B1_PID.Kp = 30;
    B1_PID.Ki = 3.0;
    B1_PID.Kd = -1.5;
    
    B2_PID.Kp = 32;
    B2_PID.Ki = 3.0;
    B2_PID.Kd = -1.0;
}
    
float Car_Wheel_PID_Realize(PID *pid, float actual_val)
{
    
    pid->Error = pid->Target_Val - actual_val;
    
    pid->Output_Val += pid->Kp * (pid->Error - pid->LastError) +
                      pid->Ki * pid->Error +
                      pid->Kd *(pid->Error - 2*pid->LastError + pid->Two_LastError);
    
    pid-> Two_LastError = pid->LastError;
    pid-> LastError = pid->Error;
    
    if(pid->Output_Val > 10000)     pid->Output_Val = +10000;
    else if(pid->Output_Val < -10000)     pid->Output_Val=-10000;
    return pid->Output_Val;
    
}
//
//
int ABS_F1_PWM_Change_WheelDirection(int Pwm)
{
    
    if(Pwm>0)
    {
        Pwm = +Pwm;
        HAL_GPIO_WritePin(GPIOC,GPIO_PIN_6,GPIO_PIN_SET);
        HAL_GPIO_WritePin(GPIOC,GPIO_PIN_7,GPIO_PIN_RESET);
    }
    else if(Pwm<=0)
    {
        Pwm = -Pwm;
        HAL_GPIO_WritePin(GPIOC,GPIO_PIN_6,GPIO_PIN_RESET);
        HAL_GPIO_WritePin(GPIOC,GPIO_PIN_7,GPIO_PIN_SET);
    }
    return Pwm;
    
}

int ABS_F2_PWM_Change_WheelDirection(int Pwm)
{
    
    if(Pwm>0)
    {
        Pwm = +Pwm;
        HAL_GPIO_WritePin(GPIOC,GPIO_PIN_9,GPIO_PIN_SET);
        HAL_GPIO_WritePin(GPIOC,GPIO_PIN_8,GPIO_PIN_RESET);
    }
    else if(Pwm<=0)
    {
        Pwm = -Pwm;
        HAL_GPIO_WritePin(GPIOC,GPIO_PIN_9,GPIO_PIN_RESET);
        HAL_GPIO_WritePin(GPIOC,GPIO_PIN_8,GPIO_PIN_SET);
    }
    return Pwm;
    
}

int ABS_M1_PWM_Change_WheelDirection(int Pwm)
{
    
    if(Pwm>0)
    {
        Pwm = +Pwm;
        HAL_GPIO_WritePin(GPIOB,GPIO_PIN_12,GPIO_PIN_SET);
        HAL_GPIO_WritePin(GPIOB,GPIO_PIN_13,GPIO_PIN_RESET);
    }
    else if(Pwm<=0)
    {
        Pwm = -Pwm;
        HAL_GPIO_WritePin(GPIOB,GPIO_PIN_12,GPIO_PIN_RESET);
        HAL_GPIO_WritePin(GPIOB,GPIO_PIN_13,GPIO_PIN_SET);
    }
    return Pwm;
    
}

int ABS_M2_PWM_Change_WheelDirection(int Pwm)
{
    
    if(Pwm>0)
    {
        Pwm = +Pwm;
        HAL_GPIO_WritePin(GPIOB,GPIO_PIN_15,GPIO_PIN_SET);
        HAL_GPIO_WritePin(GPIOB,GPIO_PIN_14,GPIO_PIN_RESET);
    }
    else if(Pwm<=0)
    {
        Pwm = -Pwm;
        HAL_GPIO_WritePin(GPIOB,GPIO_PIN_15,GPIO_PIN_RESET);
        HAL_GPIO_WritePin(GPIOB,GPIO_PIN_14,GPIO_PIN_SET);
    }
    return Pwm;
    
}

int ABS_B1_PWM_Change_WheelDirection(int Pwm)
{
    
    if(Pwm>0)
    {
        Pwm = +Pwm;
        HAL_GPIO_WritePin(GPIOB,GPIO_PIN_2,GPIO_PIN_SET);
        HAL_GPIO_WritePin(GPIOD,GPIO_PIN_2,GPIO_PIN_RESET);
    }
    else if(Pwm<=0)
    {
        Pwm = -Pwm;
        HAL_GPIO_WritePin(GPIOB,GPIO_PIN_2,GPIO_PIN_RESET);
        HAL_GPIO_WritePin(GPIOD,GPIO_PIN_2,GPIO_PIN_SET);
    }
    return Pwm;
    
}

int ABS_B2_PWM_Change_WheelDirection(int Pwm)
{
    
    if(Pwm>0)
    {
        Pwm = +Pwm;
        HAL_GPIO_WritePin(GPIOC,GPIO_PIN_5,GPIO_PIN_SET);
        HAL_GPIO_WritePin(GPIOC,GPIO_PIN_15,GPIO_PIN_RESET);
    }
    else if(Pwm<=0)
    {
        Pwm = -Pwm;
        HAL_GPIO_WritePin(GPIOC,GPIO_PIN_5,GPIO_PIN_RESET);
        HAL_GPIO_WritePin(GPIOC,GPIO_PIN_15,GPIO_PIN_SET);
    }
    return Pwm;
    
}

//
//
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if(htim->Instance == TIM17)
    {
        F1_Encoder_Value = Get_F1_Encoder_Value; Get_F1_Encoder_Value = 0;
        F2_Encoder_Value = Get_F2_Encoder_Value; Get_F2_Encoder_Value = 0;
        M1_Encoder_Value = Get_M1_Encoder_Value; Get_M1_Encoder_Value = 0;
        M2_Encoder_Value = Get_M2_Encoder_Value; Get_M2_Encoder_Value = 0;
        B1_Encoder_Value = Get_B1_Encoder_Value; Get_B1_Encoder_Value = 0;
        B2_Encoder_Value = Get_B2_Encoder_Value; Get_B2_Encoder_Value = 0;
        
        Wheel_shudu = (2*46*3.1415 * B2_Encoder_Value * 10)/(4*22*45) ;
        
        if(PID_Flag)
        {
            
            TIM2->CCR2 = ABS_F1_PWM_Change_WheelDirection( Car_Wheel_PID_Realize(&F1_PID,(2*46*3.1415*10*F1_Encoder_Value)/(4*22*45)) );
            TIM2->CCR1 = ABS_F2_PWM_Change_WheelDirection( Car_Wheel_PID_Realize(&F2_PID,(2*46*3.1415*10*F2_Encoder_Value)/(4*22*45)) );
            TIM2->CCR4 = ABS_M1_PWM_Change_WheelDirection( Car_Wheel_PID_Realize(&M1_PID,(2*46*3.1415*10*M1_Encoder_Value)/(4*22*45)) );
            TIM2->CCR3 = ABS_M2_PWM_Change_WheelDirection( Car_Wheel_PID_Realize(&M2_PID,(2*46*3.1415*10*M2_Encoder_Value)/(4*22*45)) );
           TIM15->CCR2 = ABS_B1_PWM_Change_WheelDirection( Car_Wheel_PID_Realize(&B1_PID,(2*46*3.1415*10*B1_Encoder_Value)/(4*22*45)) );
           TIM15->CCR1 = ABS_B2_PWM_Change_WheelDirection( Car_Wheel_PID_Realize(&B2_PID,(2*46*3.1415*10*B2_Encoder_Value)/(4*22*45)) );
            
            
            
        }
    }
    
}

//
//中断测量编码器数值
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
    Get_F1_Encoders(GPIO_Pin);
    Get_F2_Encoders(GPIO_Pin);
    Get_M1_Encoders(GPIO_Pin);
    Get_M2_Encoders(GPIO_Pin);
    Get_B1_Encoders(GPIO_Pin);
    Get_B2_Encoders(GPIO_Pin);
}

void Get_F1_Encoders(uint16_t GPIO_Pin)
{
  if(GPIO_Pin==GPIO_PIN_0)
  {
      __HAL_GPIO_EXTI_CLEAR_IT(GPIO_PIN_0);
      if(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_0) == 0)
      {
        if(HAL_GPIO_ReadPin(GPIOC,GPIO_PIN_14) == 1)    Get_F1_Encoder_Value++;
          else Get_F1_Encoder_Value--;
      }
      else 
      {
        if(HAL_GPIO_ReadPin(GPIOC,GPIO_PIN_14 )== 0)    Get_F1_Encoder_Value++;
          else Get_F1_Encoder_Value--;
      }
  }
  if(GPIO_Pin==GPIO_PIN_14)
  {
        __HAL_GPIO_EXTI_CLEAR_IT(GPIO_PIN_14);
      if(HAL_GPIO_ReadPin(GPIOC,GPIO_PIN_14) == 0)
      {
        if(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_0)== 0)    Get_F1_Encoder_Value++;
          else Get_F1_Encoder_Value--;
      }
      else 
      {
        if(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_0)== 1)    Get_F1_Encoder_Value++;
          else Get_F1_Encoder_Value--;
      }
  }
  
}

void Get_F2_Encoders(uint16_t GPIO_Pin)
{
  if(GPIO_Pin==GPIO_PIN_12)
  {
      __HAL_GPIO_EXTI_CLEAR_IT(GPIO_PIN_12);
      if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_12) == 0)
      {
        if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_15) == 1)    Get_F2_Encoder_Value++;
          else Get_F2_Encoder_Value--;
      }
      else 
      {
        if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_15 )== 0)    Get_F2_Encoder_Value++;
          else Get_F2_Encoder_Value--;
      }
      
  }
  if(GPIO_Pin==GPIO_PIN_15)
  {
        __HAL_GPIO_EXTI_CLEAR_IT(GPIO_PIN_15);
      if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_15) == 0)
      {
        if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_12)== 0)    Get_F2_Encoder_Value++;
          else Get_F2_Encoder_Value--;
      }
      else 
      {
        if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_12)== 1)    Get_F2_Encoder_Value++;
          else Get_F2_Encoder_Value--;
      }
  }
}

void Get_M1_Encoders(uint16_t GPIO_Pin)
{
  if(GPIO_Pin==GPIO_PIN_6)
  {
      __HAL_GPIO_EXTI_CLEAR_IT(GPIO_PIN_6);
      if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_6) == 0)
      {
        if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_5) == 1)    Get_M1_Encoder_Value++;
          else Get_M1_Encoder_Value--;
      }
      else 
      {
        if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_5 )== 0)    Get_M1_Encoder_Value++;
          else Get_M1_Encoder_Value--;
      }
  }
  if(GPIO_Pin==GPIO_PIN_5)
  {
        __HAL_GPIO_EXTI_CLEAR_IT(GPIO_PIN_5);
      if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_5) == 0)
      {
        if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_6)== 0)    Get_M1_Encoder_Value++;
          else Get_M1_Encoder_Value--;
      }
      else 
      {
        if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_6)== 1)    Get_M1_Encoder_Value++;
          else Get_M1_Encoder_Value--;
      }
  }
  
}

void Get_M2_Encoders(uint16_t GPIO_Pin)
{
  if(GPIO_Pin==GPIO_PIN_4)
  {
      __HAL_GPIO_EXTI_CLEAR_IT(GPIO_PIN_4);
      if(HAL_GPIO_ReadPin(GPIOC,GPIO_PIN_4) == 0)
      {
        if(HAL_GPIO_ReadPin(GPIOC,GPIO_PIN_13) == 1)    Get_M2_Encoder_Value++;
          else Get_M2_Encoder_Value--;
      }
      else 
      {
        if(HAL_GPIO_ReadPin(GPIOC,GPIO_PIN_13 )== 0)    Get_M2_Encoder_Value++;
          else Get_M2_Encoder_Value--;
      }
      
  }
  if(GPIO_Pin==GPIO_PIN_13)
  {
        __HAL_GPIO_EXTI_CLEAR_IT(GPIO_PIN_13);
      if(HAL_GPIO_ReadPin(GPIOC,GPIO_PIN_13) == 0)
      {
        if(HAL_GPIO_ReadPin(GPIOC,GPIO_PIN_4)== 0)    Get_M2_Encoder_Value++;
          else Get_M2_Encoder_Value--;
      }
      else 
      {
        if(HAL_GPIO_ReadPin(GPIOC,GPIO_PIN_4)== 1)    Get_M2_Encoder_Value++;
          else Get_M2_Encoder_Value--;
      }
  }
}

void Get_B1_Encoders(uint16_t GPIO_Pin)
{
  if(GPIO_Pin==GPIO_PIN_1)
  {
      __HAL_GPIO_EXTI_CLEAR_IT(GPIO_PIN_1);
      if(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_1) == 0)
      {
        if(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_9) == 1)    Get_B1_Encoder_Value++;
          else Get_B1_Encoder_Value--;
      }
      else 
      {
        if(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_9)== 0)    Get_B1_Encoder_Value++;
          else Get_B1_Encoder_Value--;
      }
  }
  if(GPIO_Pin==GPIO_PIN_9)
  {
        __HAL_GPIO_EXTI_CLEAR_IT(GPIO_PIN_9);
      if(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_9) == 0)
      {
        if(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_1)== 0)    Get_B1_Encoder_Value++;
          else Get_B1_Encoder_Value--;
      }
      else 
      {
        if(HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_1)== 1)    Get_B1_Encoder_Value++;
          else Get_B1_Encoder_Value--;
      }
  }
  
}

void Get_B2_Encoders(uint16_t GPIO_Pin)
{
  if(GPIO_Pin==GPIO_PIN_7)
  {
      __HAL_GPIO_EXTI_CLEAR_IT(GPIO_PIN_7);
      if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_7) == 0)
      {
        if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_10) == 1)    Get_B2_Encoder_Value++;
          else Get_B2_Encoder_Value--;
      }
      else 
      {
        if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_10 )== 0)    Get_B2_Encoder_Value++;
          else Get_B2_Encoder_Value--;
      }
      
  }
  if(GPIO_Pin==GPIO_PIN_10)
  {
        __HAL_GPIO_EXTI_CLEAR_IT(GPIO_PIN_10);
      if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_10) == 0)
      {
        if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_7)== 0)    Get_B2_Encoder_Value++;
          else Get_B2_Encoder_Value--;
      }
      else 
      {
        if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_7)== 1)    Get_B2_Encoder_Value++;
          else Get_B2_Encoder_Value--;
      }
  }
}


//
//
//
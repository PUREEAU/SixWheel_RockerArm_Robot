#include "stm32g4xx.h"                  // Device header
#include "variable.h"


/*
    ¶æ»ú¿ØÖÆÎ»ÖÃ
    X(500,1000,1500.2000,2500);
    
    TIM3->CCR4  = X;  Front_Left_RudderDesk
    TIM1->CCR1  = X;  Front_Right_RudderDesk
    
    TIM1->CCR4  = X;  Middle_Left_RudderDesk
    TIM1->CCR2  = X;  Middle_Right_RudderDesk
    
    TIM3->CCR2  = X;  Back_Left_RudderDesk
    TIM1->CCR3  = X;  Back_Right_RudderDesk
    
*/
void RudderDesk_On(void)
{
    
    HAL_TIM_PWM_Start(&htim1,TIM_CHANNEL_1);
    HAL_TIM_PWM_Start(&htim1,TIM_CHANNEL_2);
    HAL_TIM_PWM_Start(&htim1,TIM_CHANNEL_3);
    HAL_TIM_PWM_Start(&htim1,TIM_CHANNEL_4);
    HAL_TIM_PWM_Start(&htim3,TIM_CHANNEL_2);
    HAL_TIM_PWM_Start(&htim3,TIM_CHANNEL_4);
    
}


void RudderDesk_Off(void)
{
    HAL_TIM_PWM_Stop(&htim1,TIM_CHANNEL_1);
    HAL_TIM_PWM_Stop(&htim1,TIM_CHANNEL_2);
    HAL_TIM_PWM_Stop(&htim1,TIM_CHANNEL_3);
    HAL_TIM_PWM_Stop(&htim1,TIM_CHANNEL_4);
    HAL_TIM_PWM_Stop(&htim3,TIM_CHANNEL_2);
    HAL_TIM_PWM_Stop(&htim3,TIM_CHANNEL_4);
}


void RudderDesk_ResetOn(void)
{
    TIM3->CCR4 = TIM1->CCR1 = TIM1->CCR4 = TIM1->CCR2 = TIM3->CCR2 = TIM1->CCR3 = 1500;
    RudderDesk_On();
}


void RudderDesk_ResetOff(void)
{
    TIM3->CCR4 = TIM1->CCR1 = TIM1->CCR4 = TIM1->CCR2 = TIM3->CCR2 = TIM1->CCR3 = 1500;
    HAL_Delay(100);
    RudderDesk_Off();
}


void Handoff_Front_Back_Model(void)
{
    
    TIM3->CCR4  = 1500;
    TIM1->CCR1  = 1500;
        
    TIM1->CCR4  = 1500;
    TIM1->CCR2  = 1500;
        
    TIM3->CCR2  = 1500;
    TIM1->CCR3  = 1500;
    
}


void Handoff_Right_Left_Model(void)
{
    
    TIM3->CCR4  = 2500;
    TIM1->CCR1  = 2500;
                  
    TIM1->CCR4  = 2500;
    TIM1->CCR2  = 2500;
                  
    TIM3->CCR2  = 2500;
    TIM1->CCR3  = 2500;
    
}


void Handoff_Little_Left_HandBend(void)
{
    
    TIM3->CCR4  = 1000;
    TIM1->CCR1  = 1000;
        
    TIM1->CCR4  = 1500;
    TIM1->CCR2  = 1500;
        
    TIM3->CCR2  = 2000;
    TIM1->CCR3  = 2000;
    
}


void Handoff_Little_Right_HandBend(void)
{
    
    TIM3->CCR4  = 2000;
    TIM1->CCR1  = 2000;
        
    TIM1->CCR4  = 1500;
    TIM1->CCR2  = 1500;
        
    TIM3->CCR2  = 1000;
    TIM1->CCR3  = 1000;
    
}


void Handoff_Sharp_Left_HandBend(void)
{
    
    TIM3->CCR4  = 1250;
    TIM1->CCR1  = 1250;
                  
    TIM1->CCR4  = 1500;
    TIM1->CCR2  = 1500;
                  
    TIM3->CCR2  = 1750;
    TIM1->CCR3  = 1750;

}


void Handoff_Sharp_Right_HandBend(void)
{
    
    TIM3->CCR4  = 1750;
    TIM1->CCR1  = 1750;
                  
    TIM1->CCR4  = 1500;
    TIM1->CCR2  = 1500;
                  
    TIM3->CCR2  = 1250;
    TIM1->CCR3  = 1250;
    
}


void Handoff_Left_Avertence_Model(void)
{
    
    TIM3->CCR4  = 1000;
    TIM1->CCR1  = 1000;
                  
    TIM1->CCR4  = 1000;
    TIM1->CCR2  = 1000;
                  
    TIM3->CCR2  = 1000;
    TIM1->CCR3  = 1000;
    
}


void Handoff_Right_Avertence_Model(void)
{
    
    TIM3->CCR4  = 2000;
    TIM1->CCR1  = 2000;
                  
    TIM1->CCR4  = 2000;
    TIM1->CCR2  = 2000;
                  
    TIM3->CCR2  = 2000;
    TIM1->CCR3  = 2000;
    
}


void Handoff_Left_CircleAround_Model(void)
{
    
    TIM3->CCR4  = 2000;
    TIM1->CCR1  = 1000;
                  
    TIM1->CCR4  = 1650;
    TIM1->CCR2  = 1350;
                  
    TIM3->CCR2  = 1000;
    TIM1->CCR3  = 2000;
    
//    Control_Wheel_Direction(-1,1,-1,1,-1,1);
    
}


void Handoff_Right_CircleAround_Model(void)
{
    
    TIM3->CCR4  = 2000;
    TIM1->CCR1  = 1000;
                  
    TIM1->CCR4  = 1650;
    TIM1->CCR2  = 1350;
                  
    TIM3->CCR2  = 1000;
    TIM1->CCR3  = 2000;
    
//    Control_Wheel_Direction(1,-1,1,-1,1,-1);
    
}


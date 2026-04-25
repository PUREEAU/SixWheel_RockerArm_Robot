#include "stm32f4xx.h"                  // Device header

#include "variable.h"
#include "RS_PsTwo.h"
#include "dma.h"
#define DELAY_TIME Delay_us(5);
uint16_t Handkey;														 // 按键值读取，零时存储。
uint8_t Comd[2] = {0x01, 0x42};											 //开始命令。请求数据
int8_t Get_PS2key[40]={0};			/* 按键键码存放数组 */
uint8_t PS2_RawData[9] = {0}; //数据存储数组
PS2_TypeDef PS2_Data = {0};	//存储解码后数据的结构体 

void Demo_Work(void)
{
    if(Demo_Flag == 1)
    {
        RD_F1_Data = 2500;
        if(TIM4->CCR3 == 2500 ) RD_M1_Data = 2500;
        if(TIM4->CCR2 == 2500 ) RD_B1_Data = 2500;
        if(TIM4->CCR1 == 2500 ) RD_F2_Data = 2500;
        if(TIM2->CCR3 == 2500 ) RD_M2_Data = 2500;
        if(TIM2->CCR2 == 2500 ) 
        {
            Demo_Flag = 2;
            RD_B2_Data = 2500;
        }
    }
    else if(Demo_Flag == 2)
    {
        RD_F1_Data = 1500;
        if(TIM4->CCR3 == 1500 ) RD_M1_Data = 1500;
        if(TIM4->CCR2 == 1500 ) RD_B1_Data = 1500;
        if(TIM4->CCR1 == 1500 ) RD_F2_Data = 1500;
        if(TIM2->CCR3 == 1500 ) RD_M2_Data = 1500;
        if(TIM2->CCR2 == 1500 ) 
        {
            Demo_Flag = 0;
            RD_B2_Data = 1500;
        }
    }
    
}
//        if(F1_RD>TIM4->CCR3)TIM4->CCR3+=10;
//        else if(F1_RD<TIM4->CCR3)TIM4->CCR3-=10;
//        else if(F1_RD == TIM4->CCR3){}
//        
//        if(F2_RD>TIM2->CCR3)TIM2->CCR3+=10;
//        else if(F2_RD<TIM2->CCR3)TIM2->CCR3-=10;
//        else if(F2_RD == TIM2->CCR3){}
//            
//        if(M1_RD>TIM4->CCR2)TIM4->CCR2+=10;
//        else if(M1_RD<TIM4->CCR2)TIM4->CCR2-=10;
//        else if(M1_RD == TIM4->CCR2){}
//            
//        if(M2_RD>TIM2->CCR2)TIM2->CCR2+=10;
//        else if(M2_RD<TIM2->CCR2)TIM2->CCR2-=10;
//        else if(M2_RD == TIM2->CCR2){}
//        
//        if(B1_RD>TIM4->CCR1)TIM4->CCR1+=10;
//        else if(B1_RD<TIM4->CCR1)TIM4->CCR1-=10;
//        else if(B1_RD == TIM4->CCR1){}
//        
//        if(B2_RD>TIM2->CCR1)TIM2->CCR1+=10;
//        else if(B2_RD<TIM2->CCR1)TIM2->CCR1-=10;
//        else if(B2_RD == TIM2->CCR1){}

void Wheel_Velocity_Change(float F1_Vel,float F2_Vel,float M1_Vel,float M2_Vel,float B1_Vel,float B2_Vel)
{
    
    Setspeed_F1 = (F1_Vel/102)*36*60;
    Setspeed_F2 = -(F2_Vel/102)*36*60;
    
    Setspeed_M1 = (M1_Vel/102)*36*60;
    Setspeed_M2 = -(M2_Vel/102)*36*60;
    
    Setspeed_B1 = (B1_Vel/102)*36*60;
    Setspeed_B2 = -(B2_Vel/102)*36*60;
    
}

/**************************************************************************
函数功能：对读出来的PS2的数据进行处理,只处理按键部分
入口参数：CMD指令
返回  值：无  
//只有一个按键按下时按下为0， 未按下为1
**************************************************************************/
TypeDef_Ps2Receive REsadsad[1];


void PS2_DataKey(void)
{
//    uint8_t index;
//    PS2_ClearData();
//    PS2_ReadData();
//    
//    Handkey = (PS2_RawData[4] << 8) | PS2_RawData[3]; //这是16个按键  按下为0， 未按下为1
//    for (index = 0; index < 16; index++)
//    {
//        if ((Handkey & (1 << (MASK[index] - 1))) == 0)  //有其中一个按键按下
//        {
//                Get_PS2key[index] = 1;
//        }
//        else Get_PS2key[index] =0;
//    }
    
    HAL_UARTEx_ReceiveToIdle_DMA(&huart8,(uint8_t *)REsadsad[0].Ps2_receData,44);
    HAL_UART_Transmit(&huart7,(uint8_t *)REsadsad[0].Ps2_receData,44,60);
    HAL_Delay(100);
    
    
    PS2_Data.Key_Select = REsadsad[0].Last_PS2Data[1];
    PS2_Data.Key_Start = REsadsad[0].Last_PS2Data[4];
    
    PS2_Data.Key_Rocker_Left = REsadsad[0].Last_PS2Data[2];		/* 左摇杆按键 */
    PS2_Data.Key_Rocker_Right = REsadsad[0].Last_PS2Data[3];	/* 右摇杆按键 */
    
    /* 左侧按键部分 */
    PS2_Data.Key_L_Right = REsadsad[0].Last_PS2Data[6];
    PS2_Data.Key_L_Left = REsadsad[0].Last_PS2Data[8];
    PS2_Data.Key_L_Up = REsadsad[0].Last_PS2Data[5];
    PS2_Data.Key_L_Down = REsadsad[0].Last_PS2Data[7];
    
    /* 右侧按键部分 */
    PS2_Data.Key_R_Right = REsadsad[0].Last_PS2Data[14];
    PS2_Data.Key_R_Left = REsadsad[0].Last_PS2Data[16];
    PS2_Data.Key_R_Up = REsadsad[0].Last_PS2Data[13];
    PS2_Data.Key_R_Down = REsadsad[0].Last_PS2Data[15];
    
    /* 前置按键部分 */
    PS2_Data.Key_L1 = REsadsad[0].Last_PS2Data[11];
    PS2_Data.Key_L2 = REsadsad[0].Last_PS2Data[9];
    PS2_Data.Key_R1 = REsadsad[0].Last_PS2Data[12];
    PS2_Data.Key_R2 = REsadsad[0].Last_PS2Data[10];
    
    //摇杆值获取
    PS2_Data.Rocker_LX=REsadsad[0].Last_PS2Data[17] - 0x80;
    PS2_Data.Rocker_LY= - (REsadsad[0].Last_PS2Data[18] - 0x80);
    if(PS2_Data.Rocker_LY==1) PS2_Data.Rocker_LY=0;
    PS2_Data.Rocker_RX=REsadsad[0].Last_PS2Data[19] - 0x80;
    PS2_Data.Rocker_RY= - (REsadsad[0].Last_PS2Data[20]- 0x80);
    if(PS2_Data.Rocker_RY==1) PS2_Data.Rocker_RY=0;
}
/**************************************************************************
函数功能：向手柄发送命令
入口参数：得到一个摇杆的模拟量	 范围0~256
返回  值：无
**************************************************************************/
uint8_t PS2_AnologData(uint8_t button)
{
	return PS2_RawData[button];
}

//
    uint8_t Car_Flag=0;
void PS2_Start(void)
{

    if(PS2_Data.Key_R2 == 1 && PS2_Data.Key_Start == 1)
    {
        RudderDesk_ResetOn();
    }
    
//    if(PS2_Data.Rocker_LY>=5)
//    {
//        
//        if(Car_Flag==0)Wheel_Velocity_Change(115,115,70,70,65,65);
//        else if(Car_Flag==1)Wheel_Velocity_Change(130,150,115,140,120,150);
//        else if(Car_Flag==2)Wheel_Velocity_Change(150,130,140,115,150,120);
//        else if(Car_Flag==3)Wheel_Velocity_Change(130,170,80,160,110,160);
//        else if(Car_Flag==4)Wheel_Velocity_Change(170,130,160,80,160,110);
//        else if(Car_Flag==5)Wheel_Velocity_Change(-150,150,-160,130,-150,150);
//        
//        
//        
//    }
//    else if(PS2_Data.Rocker_LY<=-5)
//    {
//        
//        if(Car_Flag == 0)Wheel_Velocity_Change(-120,-120,-120,-120,-120,-120);
//        else if(Car_Flag==1)Wheel_Velocity_Change(-130,-150,-115,-140,-120,-150);
//        else if(Car_Flag==2)Wheel_Velocity_Change(-150,-130,-140,-115,-150,-120);
//        else if(Car_Flag==3)Wheel_Velocity_Change(-130,-170,-80,-160,-110,-160);
//        else if(Car_Flag==4)Wheel_Velocity_Change(-170,-130,-160,-80,-160,-110);
//        else if(Car_Flag==5)Wheel_Velocity_Change(150,-150,130,-160,150,-150);
//        
//    }
    if(PS2_Data.Rocker_LY>=5)
    {
        
        if(Car_Flag==0)Wheel_Velocity_Change(115,115,70,70,65,65);
        else if(Car_Flag==1)Wheel_Velocity_Change(110,130,95,120,100,130);
        else if(Car_Flag==2)Wheel_Velocity_Change(130,120,120,95,130,100);
        else if(Car_Flag==3)Wheel_Velocity_Change(110,150,60,140,90,140);
        else if(Car_Flag==4)Wheel_Velocity_Change(150,110,140,60,140,90);
        else if(Car_Flag==5)Wheel_Velocity_Change(-130,130,-140,100,-130,130);
        
    }
    else if(PS2_Data.Rocker_LY<=-5)
    {
        
        if(Car_Flag == 0)Wheel_Velocity_Change(-120,-120,-120,-120,-120,-120);
        else if(Car_Flag==1)Wheel_Velocity_Change(-110,-130,-95,-120,-100,-130);
        else if(Car_Flag==2)Wheel_Velocity_Change(-130,-110,-120,-95,-130,-100);
        else if(Car_Flag==3)Wheel_Velocity_Change(-110,-150,-60,-140,-90,-140);
        else if(Car_Flag==4)Wheel_Velocity_Change(-150,-110,-140,-60,-140,-90);
        else if(Car_Flag==5)Wheel_Velocity_Change(130,-130,110,-140,130,-130);
        
    }
    else 
    {
        Wheel_Velocity_Change(0,0,0,0,0,0);
    }

    if(PS2_Data.Key_R_Up == 1 && PS2_Data.Key_R2 != 1)
    {
        Handoff_Front_Back_Model();
    }
    else if(PS2_Data.Key_R_Down == 1)
    {
        Handoff_Right_Left_Model();
    }
    
    else if(PS2_Data.Key_R_Left == 1 && PS2_Data.Key_R1 != 1 && PS2_Data.Key_R2 != 1)
    {        Car_Flag = 1;
        Handoff_Sharp_Left_HandBend();

    }
    else if(PS2_Data.Key_R_Right == 1 && PS2_Data.Key_R1 != 1 && PS2_Data.Key_R2 != 1)
    {        Car_Flag = 2;
        Handoff_Sharp_Right_HandBend();

    }
    
    else if(PS2_Data.Key_R_Left == 1 && PS2_Data.Key_R1 == 1)
    {
        Car_Flag = 3;
        Handoff_Little_Left_HandBend();
    }
    else if(PS2_Data.Key_R_Right == 1 && PS2_Data.Key_R1 == 1)
    {
        Car_Flag = 4;
        Handoff_Little_Right_HandBend();
    }
    
    else if(PS2_Data.Key_R_Up == 1 && PS2_Data.Key_R2 == 1)
    {
        Car_Flag=5;
        Handoff_Left_CircleAround_Model();
    }
    else if(PS2_Data.Key_R_Left == 1 && PS2_Data.Key_R2 == 1)
    {
        Handoff_Left_Avertence_Model();
    }
    else if(PS2_Data.Key_R_Right == 1 && PS2_Data.Key_R2 == 1)
    {
        Handoff_Right_Avertence_Model();
    }
    else 
    {
        if( Demo_Flag == 0)
        {
            Car_Flag=0;
            Handoff_Front_Back_Model();
        }

    }
    
    if(PS2_Data.Key_L1 == 1 && PS2_Data.Key_L2 == 1 && PS2_Data.Key_R1 == 1 && PS2_Data.Key_R2 == 1 && PS2_Data.Key_L_Up == 1)
    {
        Demo_Flag = 1;
        Car_Flag = 0xFF;
    }
    if(PS2_Data.Key_L1 == 1 && PS2_Data.Key_L2 == 1 && PS2_Data.Key_R1 == 1 && PS2_Data.Key_R2 == 1 && PS2_Data.Key_L_Down == 1)
    {
        Demo_Flag = 0;
    }
    Demo_Work();
}

void PS2_Stop(void)
{
    if(PS2_Data.Key_L2 == 1 && PS2_Data.Key_Select == 1)
    {
        
        RudderDesk_ResetOff();
        
    }
}

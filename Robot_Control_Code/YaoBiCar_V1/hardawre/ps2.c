#include "PS2.h"
#include "variable.h"
uint8_t PS2_RawData[9] = {0}; //存储原始数据的数组
PS2_TypeDef PS2_Data = {0};	//存储解码后数据的结构体 
uint8_t PS2_Mode;
/*
 * PS2_CS函数的作用是控制PS2设备的片选信号（chip select）。
 * 在嵌入式系统中，片选信号通常用于控制多个设备的数据传输。
 * 当需要与某个设备进行通信时，将该设备的片选信号置为低电平，以使该设备接受数据传输。
 * 在与该设备的通信结束后，将该设备的片选信号置为高电平，以防止其他设备误接受数据传输。
 * 因此，PS2_CS函数是用来控制与PS2设备通信的时序和片选信号的函数。
 */

/*
		按键部分-->按键按下后,读取的对应按键状态为由0-->1
		Mode按键(PS2_Mode)-->按下Mode按键自动切换模式(单红灯模式<->双灯模式)
		-->
				1.单红灯模式(Get_Mode=1) --> 按键(除摇杆按键)控制模式 -> 只能够读取到按键返回值(除了摇杆按键值)
				2.双灯模式(Get_Mode=2) --> 摇杆控制模式 -> 读取到摇杆模拟值和全部按键值

		摇杆部分-->读取摇杆模拟量的范围为-128到127(摇杆不拨动时读取为0)


		
*/

void PS2_CS(uint8_t Val)
{
    if (Val)
        HAL_GPIO_WritePin(PS2_CS_GPIOx, PS2_CS_Pin, GPIO_PIN_SET);
    else
        HAL_GPIO_WritePin(PS2_CS_GPIOx, PS2_CS_Pin, GPIO_PIN_RESET);
}

void PS2_CLK(uint8_t Val)
{
    if (Val)
        HAL_GPIO_WritePin(PS2_CLK_GPIOx, PS2_CLK_Pin, GPIO_PIN_SET);
    else
        HAL_GPIO_WritePin(PS2_CLK_GPIOx, PS2_CLK_Pin, GPIO_PIN_RESET);
}

void PS2_DO(uint8_t Val)
{
    if (Val)
        HAL_GPIO_WritePin(PS2_DO_GPIOx, PS2_DO_Pin, GPIO_PIN_SET);
    else
        HAL_GPIO_WritePin(PS2_DO_GPIOx, PS2_DO_Pin, GPIO_PIN_RESET);
}
uint8_t PS2_Read_DI()
{
    return HAL_GPIO_ReadPin(PS2_DI_GPIOx, PS2_DI_Pin);
}

uint8_t PS2_ReadWrite_Byte(uint8_t TxData)
{
    uint8_t TX = TxData;
    uint8_t RX = 0;
    for (int i = 0; i < 8; i++)
    {
        if (TX & 0x01)
            PS2_DO(1);
        else
            PS2_DO(0);
        TX >>= 1;
        PS2_CLK(1);
        Delay_us(50);
        PS2_CLK(0);
        RX >>= 1;
        RX |= (PS2_Read_DI() << 7);
        Delay_us(50);
        PS2_CLK(1);
        Delay_us(50);
    }
    return RX;
}

void PS2_Decode()
{
    if (PS2_RawData[2] == 0x5A)
    {
        PS2_Data.Key_Select = (~PS2_RawData[3] >> 0) & 0x01; //选择键
        PS2_Data.Key_Start = (~PS2_RawData[3] >> 3) & 0x01;  //开始键

        //左侧按键
        PS2_Data.Key_L_Up = (~PS2_RawData[3] >> 4) & 0x01;
        PS2_Data.Key_L_Right = (~PS2_RawData[3] >> 5) & 0x01;
        PS2_Data.Key_L_Down = (~PS2_RawData[3] >> 6) & 0x01;
        PS2_Data.Key_L_Left = (~PS2_RawData[3] >> 7) & 0x01; 

        //后侧按键
        PS2_Data.Key_L2 = (~PS2_RawData[4] >> 0) & 0x01;
        PS2_Data.Key_R2 = (~PS2_RawData[4] >> 1) & 0x01;
        PS2_Data.Key_L1 = (~PS2_RawData[4] >> 2) & 0x01;
        PS2_Data.Key_R1 = (~PS2_RawData[4] >> 3) & 0x01;

        //右侧按键
        PS2_Data.Key_R_Up = (~PS2_RawData[4] >> 4) & 0x01;
        PS2_Data.Key_R_Right = (~PS2_RawData[4] >> 5) & 0x01;
        PS2_Data.Key_R_Down = (~PS2_RawData[4] >> 6) & 0x01;
        PS2_Data.Key_R_Left = (~PS2_RawData[4] >> 7) & 0x01;

        if (PS2_RawData[1] == 0x41)
        { //无灯模式(按键值模拟,不包括摇杆按键)
                    
                        PS2_Mode=1;			//模式标志位
                        
                    
                        PS2_Data.Rocker_LX = 0;
            PS2_Data.Rocker_LY = 0;
    
            PS2_Data.Rocker_RX = 0;
            PS2_Data.Rocker_RY = 0;	
                    
        }
        else if (PS2_RawData[1] == 0x73)
        { //红灯模式(摇杆值+按键值模拟)
                        PS2_Mode=2;				//模式标志位
                    
            //摇杆按键
            PS2_Data.Key_Rocker_Left = (~PS2_RawData[3] >> 1) & 0x01;
            PS2_Data.Key_Rocker_Right = (~PS2_RawData[3] >> 2) & 0x01;

            //摇杆值
            PS2_Data.Rocker_LX = PS2_RawData[7] - 0x80;
            PS2_Data.Rocker_LY = -1 - (PS2_RawData[8] - 0x80);
            PS2_Data.Rocker_RX = PS2_RawData[5] - 0x80;
            PS2_Data.Rocker_RY = -1 - (PS2_RawData[6] - 0x80);
        }
    }
}


void PS2_Read_Data(void)
{
    PS2_CS(0);
    PS2_RawData[0] = PS2_ReadWrite_Byte(0x01); // 0
    PS2_RawData[1] = PS2_ReadWrite_Byte(0x42); // 1
    for (int i = 2; i < 9; i++)
        PS2_RawData[i] = PS2_ReadWrite_Byte(0xff);
    PS2_CS(1);
    PS2_Decode();
}
//
    uint8_t Car_Flag=0;
void PS2_Start(void)
{

    if(PS2_Data.Key_R2 == 1 && PS2_Data.Key_Start == 1)
    {
        Motor_Advance_On();
        RudderDesk_ResetOn();
    }
    
    if(PS2_Data.Rocker_LY>=5)
    {
        if(Car_Flag==0)Wheel_Velocity_Change(200,200,200,200,200,200);
        else if(Car_Flag==1)Wheel_Velocity_Change(-200,200,-200,200,-200,200);
        
            Motor_Advance_On();
            PID_Flag=1;
        
    }
    else if(PS2_Data.Rocker_LY<=-5)
    {
        if(Car_Flag == 0)Wheel_Velocity_Change(-200,-200,-200,-200,-200,-200);
        else if(Car_Flag==1)Wheel_Velocity_Change(200,-200,200,-200,200,-200);
        
            Motor_BackOff_On();
            PID_Flag=1;
    }
    else 
    {
        Wheel_Velocity_Change(0,0,0,0,0,0);
        Motor_Off();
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
    {
        Handoff_Little_Left_HandBend();
    }
    else if(PS2_Data.Key_R_Right == 1 && PS2_Data.Key_R1 != 1 && PS2_Data.Key_R2 != 1)
    {
        Handoff_Little_Right_HandBend();
    }
    
    else if(PS2_Data.Key_R_Left == 1 && PS2_Data.Key_R1 == 1)
    {
        Handoff_Sharp_Left_HandBend();
    }
    else if(PS2_Data.Key_R_Right == 1 && PS2_Data.Key_R1 == 1)
    {
        Handoff_Sharp_Right_HandBend();
    }
    
    else if(PS2_Data.Key_R_Up == 1 && PS2_Data.Key_R2 == 1)
    {
        Car_Flag=1;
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
        Car_Flag=0;
        Handoff_Front_Back_Model();
    }
//    if(PS2_Data.Key_R_Right == 1)
//    {
//        Handoff_Left_CircleAround_Model();
//    }
}

void PS2_Stop(void)
{
    if(PS2_Data.Key_L2 == 1 && PS2_Data.Key_Select == 1)
    {
        
        RudderDesk_ResetOff();
        Motor_Off();
        
    }
}
/* 摇杆值转换函数(控制舵机转向部分) */
int16_t Get_PS2_TurnAnolog(int16_t Servo)
{
    return 0;
}




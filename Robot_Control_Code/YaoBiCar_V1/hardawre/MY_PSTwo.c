#include "stm32g4xx.h"                  // Device header
#include "variable.h"
#include "MY_PSTwo.h"

#define DELAY_TIME Delay_us(5);
uint16_t Handkey;														 // 按键值读取，零时存储。
uint8_t Comd[2] = {0x01, 0x42};											 //开始命令。请求数据
uint8_t Get_PS2key[16]={0};			/* 按键键码存放数组 */
uint8_t PS2_RawData[9] = {0}; //数据存储数组
PS2_TypeDef PS2_Data = {0};	//存储解码后数据的结构体 

uint16_t MASK[] = {
	PSB_SELECT,
	PSB_L3,
	PSB_R3,
	PSB_START,
	PSB_PAD_UP,
	PSB_PAD_RIGHT,
	PSB_PAD_DOWN,
	PSB_PAD_LEFT,
	PSB_L2,
	PSB_R2,
	PSB_L1,
	PSB_R1,
	PSB_GREEN,
	PSB_RED,
	PSB_BLUE,
	PSB_PINK};



/**************************************************************************
函数功能：向手柄发送命令
入口参数：CMD指令
返回  值：无
**************************************************************************/
void PS2_Cmd(uint8_t CMD)
{
	volatile uint16_t ref = 0x01;
	PS2_RawData[1] = 0;            //接收到的数据(位)
	for (ref = 0x01; ref < 0x0100; ref <<= 1)
	{
		if (ref & CMD)
		{
			DO_H; //输出一位控制位
		}
		else
			DO_L;

		CLK_H; //时钟拉高
		DELAY_TIME;
		CLK_L;
		DELAY_TIME;
		CLK_H;
		if (DI)
			PS2_RawData[1] = ref | PS2_RawData[1];
	}
	Delay_us(16);
}
/**************************************************************************
函数功能：判断是否为红灯模式,0x41=模拟绿灯，0x73=模拟红灯
入口参数：CMD指令
返回  值：0，红灯模式  其他，其他模式
**************************************************************************/
uint8_t PS2_RedLight(void)
{
	CS_L;
	PS2_Cmd(Comd[0]); //开始命令
	PS2_Cmd(Comd[1]); //请求数据
	CS_H;
	if (PS2_RawData[1] == 0X73)
		return 0;
	else
		return 1;
}
/**************************************************************************
函数功能：读取手柄数据
入口参数：无
返回  值：无
**************************************************************************/

//按十六进制位形式接受按下对应按键发送的数据(0000 0000)
void PS2_ReadData(void)
{
	volatile uint8_t byte = 0;
	volatile uint16_t ref = 0x01;
	CS_L;
	PS2_Cmd(Comd[0]);				 //开始命令
	PS2_Cmd(Comd[1]);				 //请求数据
	for (byte = 2; byte < 9; byte++) //开始接受数据
	{
		for (ref = 0x01; ref < 0x100; ref <<= 1)
		{
			CLK_H;
			DELAY_TIME;
			CLK_L;
			DELAY_TIME;
			CLK_H;
			if (DI)
				PS2_RawData[byte] = ref | PS2_RawData[byte];
		}
		Delay_us(16);
	}
	CS_H;
}
/**************************************************************************
函数功能：对读出来的PS2的数据进行处理,只处理按键部分
入口参数：CMD指令
返回  值：无  
//只有一个按键按下时按下为0， 未按下为1
**************************************************************************/
void PS2_DataKey(void)
{
    uint8_t index;
    PS2_ClearData();
    PS2_ReadData();
    
    Handkey = (PS2_RawData[4] << 8) | PS2_RawData[3]; //这是16个按键  按下为0， 未按下为1
    for (index = 0; index < 16; index++)
    {
        if ((Handkey & (1 << (MASK[index] - 1))) == 0)  //有其中一个按键按下
        {
                Get_PS2key[index] = 1;
        }
        else Get_PS2key[index] =0;
    }
    PS2_Data.Key_Select = Get_PS2key[0];
    PS2_Data.Key_Start = Get_PS2key[3];
    
    PS2_Data.Key_Rocker_Left = Get_PS2key[1];		/* 左摇杆按键 */
    PS2_Data.Key_Rocker_Right = Get_PS2key[2];	/* 右摇杆按键 */
    
    /* 左侧按键部分 */
    PS2_Data.Key_L_Right = Get_PS2key[5];
    PS2_Data.Key_L_Left = Get_PS2key[7];
    PS2_Data.Key_L_Up = Get_PS2key[4];
    PS2_Data.Key_L_Down = Get_PS2key[6];
    
    /* 右侧按键部分 */
    PS2_Data.Key_R_Right = Get_PS2key[13];
    PS2_Data.Key_R_Left = Get_PS2key[15];
    PS2_Data.Key_R_Up = Get_PS2key[12];
    PS2_Data.Key_R_Down = Get_PS2key[14];
    
    /* 前置按键部分 */
    PS2_Data.Key_L1 = Get_PS2key[10];
    PS2_Data.Key_L2 = Get_PS2key[8];
    PS2_Data.Key_R1 = Get_PS2key[11];
    PS2_Data.Key_R2 = Get_PS2key[9];
    
    //摇杆值获取
    PS2_Data.Rocker_LX=PS2_AnologData(PSS_LX) - 0x80;
    PS2_Data.Rocker_LY= - (PS2_AnologData(PSS_LY) - 0x80);
    if(PS2_Data.Rocker_LY==1) PS2_Data.Rocker_LY=0;
    PS2_Data.Rocker_RX=PS2_AnologData(PSS_RX) - 0x80;
    PS2_Data.Rocker_RY= - (PS2_AnologData(PSS_RY) - 0x80);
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

//清除数据缓冲区
void PS2_ClearData()
{
	uint8_t a;
	for (a = 0; a < 9; a++)
		PS2_RawData[a] = 0x00;
}
/******************************************************
函数功能: 手柄震动函数，
Calls:		 void PS2_Cmd(uint8_t CMD);
入口参数: motor1:右侧小震动电机 0x00关，其他开
	        motor2:左侧大震动电机 0x40~0xFF 电机开，值越大 震动越大
返回  值:无
******************************************************/
void PS2_Vibration(uint8_t motor1, uint8_t motor2)
{
	CS_L;
	Delay_us(16);
	PS2_Cmd(0x01); //开始命令
	PS2_Cmd(0x42); //请求数据
	PS2_Cmd(0X00);
	PS2_Cmd(motor1);
	PS2_Cmd(motor2);
	PS2_Cmd(0X00);
	PS2_Cmd(0X00);
	PS2_Cmd(0X00);
	PS2_Cmd(0X00);
	CS_H;
	Delay_us(16);
}
/**************************************************************************
函数功能：short poll
入口参数：无
返回  值：无
**************************************************************************/
void PS2_ShortPoll(void)
{
	CS_L;
	Delay_us(16);
	PS2_Cmd(0x01);
	PS2_Cmd(0x42);
	PS2_Cmd(0X00);
	PS2_Cmd(0x00);
	PS2_Cmd(0x00);
	CS_H;
	Delay_us(16);
}
/**************************************************************************
函数功能：进入配置
入口参数：无
返回  值：无
**************************************************************************/
void PS2_EnterConfing(void)
{
	CS_L;
	Delay_us(16);
	PS2_Cmd(0x01);
	PS2_Cmd(0x43);
	PS2_Cmd(0X00);
	PS2_Cmd(0x01);
	PS2_Cmd(0x00);
	PS2_Cmd(0X00);
	PS2_Cmd(0X00);
	PS2_Cmd(0X00);
	PS2_Cmd(0X00);
	CS_H;
	Delay_us(16);
}
/**************************************************************************
函数功能：发送模式设置
入口参数：无
返回  值：无
**************************************************************************/
void PS2_TurnOnAnalogMode(void)
{
    CS_L;
    PS2_Cmd(0x01);
    PS2_Cmd(0x44);
    PS2_Cmd(0X00);
    PS2_Cmd(0x01); //analog=0x01;digital=0x00  软件设置发送模式
    PS2_Cmd(0x03); //Ox03锁存设置，即不可通过按键“MODE”设置模式。
                //0xEE不锁存软件设置，可通过按键“MODE”设置模式。
    PS2_Cmd(0X00);
    PS2_Cmd(0X00);
    PS2_Cmd(0X00);
    PS2_Cmd(0X00);
    CS_H;
    Delay_us(16);
}
/**************************************************************************
函数功能：振动设置
入口参数：无
返回  值：无
**************************************************************************/
void PS2_VibrationMode(void)
{
	CS_L;
	Delay_us(16);
	PS2_Cmd(0x01);
	PS2_Cmd(0x4D);
	PS2_Cmd(0X00);
	PS2_Cmd(0x00);
	PS2_Cmd(0X01);
	CS_H;
	Delay_us(16);
}
/**************************************************************************
函数功能：完成并保存配置
入口参数：无
返回  值：无
**************************************************************************/
void PS2_ExitConfing(void)
{
	CS_L;
	Delay_us(16);
	PS2_Cmd(0x01);
	PS2_Cmd(0x43);
	PS2_Cmd(0X00);
	PS2_Cmd(0x00);
	PS2_Cmd(0x5A);
	PS2_Cmd(0x5A);
	PS2_Cmd(0x5A);
	PS2_Cmd(0x5A);
	PS2_Cmd(0x5A);
	CS_H;
	Delay_us(16);
}
/**************************************************************************
函数功能：手柄配置初始化
入口参数：无
返回  值：无
**************************************************************************/
void PS2_SetInit(void)
{
	PS2_ShortPoll();
	PS2_ShortPoll();
	PS2_ShortPoll();
	PS2_EnterConfing();		//进入配置模式
	PS2_TurnOnAnalogMode(); //“红绿灯”配置模式，并选择是否保存
	//PS2_VibrationMode();	//开启震动模式
	PS2_ExitConfing(); //完成并保存配置
}
//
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
//        if(Car_Flag==0)Wheel_Velocity_Change(200,200,200,200,200,200);
        
        if(Car_Flag==0)Wheel_Velocity_Change(200,200,200,200,200,200);
        else if(Car_Flag==1)Wheel_Velocity_Change(-200,200,-200,200,-200,200);
        
            Motor_Advance_On();
            PID_Flag=1;
        
    }
    else if(PS2_Data.Rocker_LY<=-5)
    {
//        if(Car_Flag == 0)Wheel_Velocity_Change(-200,-200,-200,-200,-200,-200);
        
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

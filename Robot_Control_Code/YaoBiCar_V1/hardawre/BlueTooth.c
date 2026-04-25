#include "stm32g4xx.h"                  // Device header
#include "variable.h"
#include "BlueTooth.h"
#include "RudderDesk.h"
VofaTransmit_Typedef Send_Data[2];
VofaReceive_Typedef Receive_PID_Array[2];
uint8_t Car_on_off = 0;
void BlueTooth_DMA_Init(void)
{
    Send_Data[0].Turban[0] = 0x00;
    Send_Data[0].Turban[1] = 0x00;
    Send_Data[0].Turban[2] = 0x80;
    Send_Data[0].Turban[3] = 0x7f;
    
}

void MA_Send_IntData(float length)
{
    
    Send_Data[1].float_data = Wheel_shudu;
    HAL_UART_Transmit_DMA(&huart4,(uint8_t *) Receive_PID_Array,8);
    
}
//
//
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
    
    if(Receive_PID_Array[0].Turban[0] == 0xDD && Receive_PID_Array[0].Turban[3] == 0xFF)
    {
        if(Receive_PID_Array[1].Turban[3] == 0x01) RudderDesk_Blue_Flag=1;
        if(Receive_PID_Array[1].Turban[3] == 0x02) RudderDesk_Blue_Flag=2;
        if(Receive_PID_Array[1].Turban[3] == 0x03) RudderDesk_Blue_Flag=3;
        if(Receive_PID_Array[1].Turban[3] == 0x04) RudderDesk_Blue_Flag=4;
        if(Receive_PID_Array[1].Turban[3] == 0x05) RudderDesk_Blue_Flag=5;
        if(Receive_PID_Array[1].Turban[3] == 0x06) RudderDesk_Blue_Flag=6;
    }
    if(Receive_PID_Array[0].Turban[0] == 0xDD && Receive_PID_Array[0].Turban[3] == 0xFE)
    {
        if(Receive_PID_Array[1].Turban[3] == 0x01) RudderDesk_Blue_Flag=7;
        if(Receive_PID_Array[1].Turban[3] == 0x02) RudderDesk_Blue_Flag=8;
        if(Receive_PID_Array[1].Turban[3] == 0x03) RudderDesk_Blue_Flag=9;
        if(Receive_PID_Array[1].Turban[3] == 0x04) RudderDesk_Blue_Flag=10;
    }
    if(Receive_PID_Array[0].Turban[0] == 0xDD && Receive_PID_Array[0].Turban[3] == 0xFD)
    {
        if(Receive_PID_Array[1].Turban[3] == 0x01) RudderDesk_Blue_Flag=11;
        if(Receive_PID_Array[1].Turban[3] == 0x02) RudderDesk_Blue_Flag=12;
        if(Receive_PID_Array[1].Turban[3] == 0x03) RudderDesk_Blue_Flag=13;
        if(Receive_PID_Array[1].Turban[3] == 0x04) RudderDesk_Blue_Flag=14;
    }
    if(Receive_PID_Array[0].Turban[0] == 0xAA && Receive_PID_Array[0].Turban[1] == 0xFF)
    {
        if(Receive_PID_Array[1].Turban[3] == 0xFF) Motor_Blue_Flag=1;
        if(Receive_PID_Array[1].Turban[3] == 0xAA) Motor_Blue_Flag=2;
        if(Receive_PID_Array[1].Turban[3] == 0x0A) Motor_Blue_Flag=3;
    }
    HAL_UART_Receive_DMA(&huart4,(uint8_t *) Receive_PID_Array, 8);
    
}

void Blue_Ctr_Motor(void)
{
    if(Motor_Blue_Flag == 1)
    {
        PID_Flag=1;
        Motor_Blue_Flag=0;
        Motor_Advance_On();
    }
    if(Motor_Blue_Flag == 2)
    {
        PID_Flag=0;
        Motor_Blue_Flag=0;
        Motor_Off();
    }
    if(Motor_Blue_Flag == 3)
    {
        PID_Flag=1;
        Motor_Blue_Flag=0;
        Motor_BackOff_On();
    }
}

void Blue_Ctr_RudderDesk(void)
{
    if(RudderDesk_Blue_Flag == 1)
    {
        RudderDesk_On();
        RudderDesk_Blue_Flag=0;
    }
    if(RudderDesk_Blue_Flag == 2)
    {
        RudderDesk_Off();
        RudderDesk_Blue_Flag=0;
    }
    
    if(RudderDesk_Blue_Flag == 3)
    {
        RudderDesk_ResetOn();
        RudderDesk_Blue_Flag=0;
    }
    
    if(RudderDesk_Blue_Flag == 4)
    {
        RudderDesk_ResetOff();
        RudderDesk_Blue_Flag=0;
    }
    
    if(RudderDesk_Blue_Flag == 5)
    {
        Handoff_Front_Back_Model();
        RudderDesk_Blue_Flag=0;
    }
    
    if(RudderDesk_Blue_Flag == 6)
    {
        Handoff_Right_Left_Model();
        RudderDesk_Blue_Flag=0;
    }
    
    if(RudderDesk_Blue_Flag == 7)
    {
        Handoff_Little_Left_HandBend();
        RudderDesk_Blue_Flag=0;
    }
    
    if(RudderDesk_Blue_Flag == 8)
    {
        Handoff_Little_Right_HandBend();
        RudderDesk_Blue_Flag=0;
    }
    
    if(RudderDesk_Blue_Flag == 9)
    {
        Handoff_Sharp_Left_HandBend();
        RudderDesk_Blue_Flag=0;
    }
    
    if(RudderDesk_Blue_Flag == 10)
    {
        Handoff_Sharp_Right_HandBend();
        RudderDesk_Blue_Flag=0;
    }
    
    if(RudderDesk_Blue_Flag == 11)
    {
        Handoff_Left_Avertence_Model();
        RudderDesk_Blue_Flag=0;
    }
    
    if(RudderDesk_Blue_Flag == 12)
    {
        Handoff_Right_Avertence_Model();
        RudderDesk_Blue_Flag=0;
    }
    
    if(RudderDesk_Blue_Flag == 13)
    {
        Handoff_Left_CircleAround_Model();
        RudderDesk_Blue_Flag=0;
    }
    
    if(RudderDesk_Blue_Flag == 14)
    {
        Handoff_Right_CircleAround_Model();
        RudderDesk_Blue_Flag=0;
    }
}


/* ------------------通过重定向将printf函数映射到串口1上-------------------*/
#if !defined(__MICROLIB)

//#pragma import(__use_no_semihosting)
__asm (".global __use_no_semihosting\n\t");
void _sys_exit(int x) //避免使用半主机模式
{
  x = x;
}
//__use_no_semihosting was requested, but _ttywrch was 
void _ttywrch(int ch)
{
    ch = ch;
}
//struct __FILE
//{
//  int handle;
//};
FILE __stdout;

#endif

#if defined ( __GNUC__ ) && !defined (__clang__) 
#define PUTCHAR_PROTOTYPE int __io_putchar(int ch)
#else
#define PUTCHAR_PROTOTYPE int fputc(int ch, FILE *f)
#endif 
PUTCHAR_PROTOTYPE
{
  /* 实现串口发送一个字节数据的函数 */
  //serial_write(&serial2, (uint8_t)ch); //发送一个自己的数据到串口
	HAL_UART_Transmit(&huart4, (uint8_t *)&ch, 1, 50);
  return ch;
}
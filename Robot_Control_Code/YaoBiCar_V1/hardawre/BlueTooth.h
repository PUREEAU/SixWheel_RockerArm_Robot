#ifndef __DMAUSART1_H_
#define __DMAUSART1_H_
#include "stm32g4xx.h"                  // Device header


typedef union Vofa_Receive
{
    
    char Turban[4];
    float float_data;
    
}VofaReceive_Typedef;

typedef union Vofa_Transmit
{
    
    char Turban[4];
    float float_data;
    
}VofaTransmit_Typedef;

typedef struct
{
    int PID[3];
    
}PID_Change_Typedef;

struct PID
{
    uint8_t Target_Val;
    float Kp;
    float Ki;
    float Kd;
    uint8_t err;
    uint8_t Integral;
    uint8_t err_last;
    uint8_t actual_val;
};

extern VofaTransmit_Typedef Send_Data[];
extern VofaReceive_Typedef Receive_PID_Array[];
extern uint8_t Car_on_off;

void BlueTooth_DMA_Init();
void MA_Send_IntData(float length);

void Blue_Ctr_Motor(void);
void Blue_Ctr_RudderDesk(void);




#endif

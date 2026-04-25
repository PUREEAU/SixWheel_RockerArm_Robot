#include "delay.h"


void Delay_us(uint32_t udelay)    //¶¨Òåhal¿âus¼¶ÑÓ³Ù
{
    uint32_t startval, tickn, delays, wait;
    
    startval = SysTick->VAL;
    tickn = HAL_GetTick();
    delays = udelay * 170;
    if (delays > startval)
    {
        while (HAL_GetTick() == tickn)
        {
        
        }
        wait = 170000 + startval - delays;
        while (wait < SysTick->VAL)
        {
        
        }
    }
    else
    {
        wait = startval - delays;
        while (wait < SysTick->VAL && HAL_GetTick() == tickn)
        {
        
        }
    }
}



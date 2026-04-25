/* USER CODE BEGIN Header */
/* USER CODE END Header */
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __USART_H__
#define __USART_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* USER CODE BEGIN Includes */

#include "ring_buffer.h"

extern DMA_HandleTypeDef hdma_uart8_rx;

/* USER CODE END Includes */

extern UART_HandleTypeDef huart7;

extern UART_HandleTypeDef huart8;

extern UART_HandleTypeDef huart2;

extern UART_HandleTypeDef huart6;

/* USER CODE BEGIN Private defines */
/* USER CODE END Private defines */

void MX_UART7_Init(void);
void MX_UART8_Init(void);
void MX_USART2_UART_Init(void);
void MX_USART6_UART_Init(void);

/* USER CODE BEGIN Prototypes */
typedef struct {
    UART_HandleTypeDef *pUSARTx;
    RingBufferTypeDef *sendBuf;
    RingBufferTypeDef  *recvBuf;
}Usart_DataTypeDef;
#define USART_RECV_BUF_SIZE 500
#define USART_SEND_BUF_SIZE 500

extern RingBufferTypeDef usart1SendRingBuf;
extern RingBufferTypeDef usart1RecvRingBuf;
extern Usart_DataTypeDef usart6;
extern uint8_t usart1SendBuf[USART_SEND_BUF_SIZE+1];
extern uint8_t usart1RecvBuf[USART_RECV_BUF_SIZE+1];
void Usart_SendAll(Usart_DataTypeDef *usart);
/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif

#endif /* __USART_H__ */


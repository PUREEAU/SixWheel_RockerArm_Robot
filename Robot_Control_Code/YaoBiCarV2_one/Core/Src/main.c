/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2024 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "can.h"
#include "dma.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "variable.h"
#include "RS_PsTwo.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */
//    Setspeed_F1 = (Wheel_F1/102)*36*60;
//    Setspeed_F2 = (Wheel_F2/102)*36*60;
//    Setspeed_M1 = (Wheel_M1/102)*36*60;
//    Setspeed_M2 = (Wheel_M2/102)*36*60;
//    Setspeed_B1 = (Wheel_B1/102)*36*60;
//    Setspeed_B2 = (Wheel_B2/102)*36*60;
  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_CAN1_Init();
  MX_CAN2_Init();
  MX_USART2_UART_Init();
  MX_TIM4_Init();
  MX_TIM3_Init();
  MX_TIM2_Init();
  MX_TIM1_Init();
  MX_USART6_UART_Init();
  MX_UART8_Init();
  MX_UART7_Init();
  /* USER CODE BEGIN 2 */
    
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  
    HAL_TIM_Base_Start_IT(&htim1);
    HAL_TIM_Base_Start_IT(&htim3);
    
    HAL_UARTEx_ReceiveToIdle_DMA(&huart2,(uint8_t *)Receive_PID_Array,8);
    
    Motor_Init();
    RudderDesk_ResetOn();
    
    
while (1)
  {
//        if(REsadsad[0].Last_PS2Data[0] != 0xDF && REsadsad[0].Last_PS2Data[20] != 0xFF)
//      {
//            HAL_DMA_Abort(&hdma_uart8_rx);
////            DMA1_Channel6->CCR &= ~(DMA_CCR_EN);             //disable the dma 
////            DMA1_Channel6->CNDTR = 20;          //Set the length
////            DMA1_Channel6->CCR |= DMA_CCR_EN;                //enable the dma
//      }
      
      PS2_DataKey();
      PS2_Start();
//      Blue_Ctr_RudderDesk();
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
      
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 6;
  RCC_OscInitStruct.PLL.PLLN = 168;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 4;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */
int CNT_TIM2_PID;
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if(htim->Instance == TIM3)
    {
        CNT_TIM2_PID++;
        if(CNT_TIM2_PID>=2)
        {
            
            CNT_TIM2_PID = 0;
            PID_Proc(&F1_motor_pid,F1_Motordata->speed_rpm,Setspeed_F1);
            PID_Proc(&F2_motor_pid,F2_Motordata->speed_rpm,Setspeed_F2);
            PID_Proc(&M1_motor_pid,M1_Motordata->speed_rpm,Setspeed_M1);
            PID_Proc(&M2_motor_pid,M2_Motordata->speed_rpm,Setspeed_M2);
            PID_Proc(&B1_motor_pid,B1_Motordata->speed_rpm,Setspeed_B1);
            PID_Proc(&B2_motor_pid,B2_Motordata->speed_rpm,Setspeed_B2);
            
            CAN_cmd_Frontend(F1_motor_pid.out,F2_motor_pid.out,M1_motor_pid.out,M2_motor_pid.out);//PID???
            CAN_cmd_Backend(B1_motor_pid.out,B2_motor_pid.out,0,0);
//            DMA_Send_IntData();
        }
    }
    
    if(htim->Instance == TIM1)
    {
        RD_Work(RD_F1_Data,RD_F2_Data,RD_M1_Data,RD_M2_Data,RD_B1_Data,RD_B2_Data);
    }
    
}

//void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart){

//    if(huart->Instance == USART6){
//        HAL_UART_Receive_IT(&huart6,&ucTemp2, sizeof(ucTemp2));
//        RingBuffer_Push(usart6.recvBuf, ucTemp2);
//    }

//}



/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

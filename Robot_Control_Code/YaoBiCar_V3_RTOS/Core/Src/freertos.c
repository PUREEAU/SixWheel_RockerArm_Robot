/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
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
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "Variable.h"
#include "JoyStick.h"
#include "stdio.h"
#include "event_groups.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
#define evKey_L_Up    (1 << 6)
#define evKey_L_Left  (1 << 5)
#define evKey_L_Down  (1 << 8)
#define evKey_L_Right (1 << 7)
#define evKey_R_Up    (1 << 10)
#define evKey_R_Left  (1 << 9)
#define evKey_R_Down  (1 << 12)
#define evKey_R_Right (1 << 11)
#define evKey_L1        (1 << 13)
#define evKey_L2        (1 << 14)
#define evKey_R1        (1 << 15)
#define evKey_R2        (1 << 16)
#define evKey_Rocker_Left     (1 << 17)
#define evKey_Rocker_Right    (1 << 18)

void Get_AllTask(void);
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */

/* Car_InIt_Cariable */
osThreadId_t CarInitTaskHandle;
const osThreadAttr_t CarInitTask_attributes = {
  .name = "CarInitTask",
  .stack_size = 172 * 4,
  .priority = (osPriority_t) osPriorityRealtime7,
};

/* USER CODE END Variables */
/* Definitions for FreeTask */
osThreadId_t FreeTaskHandle;
const osThreadAttr_t FreeTask_attributes = {
  .name = "FreeTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityLow,
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */
void Car_Init_Task(void *argument);
/* USER CODE END FunctionPrototypes */

void Free_Task(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
    CarInitTaskHandle = osThreadNew(Car_Init_Task,NULL,&CarInitTask_attributes);
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of FreeTask */
  FreeTaskHandle = osThreadNew(Free_Task, NULL, &FreeTask_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  
  
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_Free_Task */
/**
  * @brief  Function implementing the FreeTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_Free_Task */
void Free_Task(void *argument)
{
  /* USER CODE BEGIN Free_Task */
  /* Infinite loop */
  for(;;)
  {
      PS2_DataKey(); // ���� PS2 ����
      PS2_Start();
      
//        task_count1=uxTaskGetNumberOfTasks();
//        printf("task_count1%d  ",task_count1);
      
//      Get_AllTask();
        osDelay(50);
      
  }
  /* USER CODE END Free_Task */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */
//EventGroupHandle_t xEventGroup;
//uint32_t flay_work=10000;
//EventBits_t uxBits;
//void tkRudderDesk_ResetOn(void *argument)
//{
//    for (;;)
//    {
//        // �ȴ��¼���λ�����Զ����λ
//        uxBits = xEventGroupWaitBits(xEventGroup, evKey_L2 | evKey_R2 | evKey_L_Up | evKey_R_Up, pdFALSE, pdTRUE, portMAX_DELAY);
//        
//        // ����Ƿ��ĸ�λͬʱΪ 1
//        if ((uxBits & evKey_L2) && (uxBits & evKey_R2) && (uxBits & evKey_L_Up) && (uxBits & evKey_R_Up)) {
//            // �ĸ�����ͬʱ�����£�ִ����Ӧ����
//            printf("All keys pressed simultaneously!\n");
//            RudderDesk_ResetOn();
//            flay_work--;
//            osDelay(80);
//        }
//    }
//}

void Car_Init_Task(void *argument)
{
    
  for(;;)
  {
      
        HAL_TIM_Base_Start_IT(&htim1);
        HAL_TIM_Base_Start_IT(&htim3);
        HAL_TIM_Base_Start_IT(&htim12);
        Motor_Init();
        RudderDesk_ResetOn();
        HAL_UARTEx_ReceiveToIdle_DMA(&huart8,(uint8_t *)JoyStick_PackageData,20);
        
//        xEventGroup = xEventGroupCreate();
//        
//        xTaskCreate(tkRudderDesk_ResetOn,"tkRudderDesk_ResetOn",600,NULL,4,NULL);
      
        vTaskDelete(CarInitTaskHandle);
      
  }
  
}

uint32_t bits_to_set = 0; 
BaseType_t xHigherPriorityTaskWoken, xResult;
// UART �����¼��ص�����
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef *huart, uint16_t Size)
{
    if(huart == &huart8) // ����Ƿ��� huart8 �Ļص�
    {
        
        
//        // ���� joystick ��װ���ݣ�ȷ����Щλ��Ҫ����
//        for (int i = 0; i < 20; i++)
//        {
//            if (JoyStick_PackageData[i] == 1)
//            {
//                bits_to_set |= (1 << i); // ���ö�Ӧ��λ
//            }
//        }
//        
//        // ��ʼ�� xHigherPriorityTaskWoken Ϊ pdFALSE
//        xHigherPriorityTaskWoken = pdFALSE;
//        
//        // ʹ�ô� ISR �����¼���λ����
//        xResult = xEventGroupSetBitsFromISR(
//                                xEventGroup,   // Ҫ�������¼���
//                                bits_to_set,       // Ҫ���õ�λ����
//                                &xHigherPriorityTaskWoken ); // �Ƿ��и������ȼ����񱻻���
//        
//        // ����Ƿ�ɹ�������λ
//        if( xResult != pdFAIL )
//        {
//            // ����и������ȼ����񱻻��ѣ������������л�
//            portYIELD_FROM_ISR( xHigherPriorityTaskWoken );
//        }
//        
//        bits_to_set = 0; // ���� bits_to_set �Ա��´�ʹ��
    }
}

// ��ȡ����������Ϣ�ĺ���
void Get_AllTask(void)
{
    uint32_t TotalRunTime;
    UBaseType_t ArraySize, x;
    TaskStatus_t *StatusArray;
    
    // ��ӡ�ָ���
    printf("/*********312:123()312*****/\r\n");
    
    // ��ȡϵͳ�����������
    ArraySize = uxTaskGetNumberOfTasks();
    
    // �����ڴ����ڴ洢����״̬����
    StatusArray = pvPortMalloc(ArraySize * sizeof(TaskStatus_t));
    
    if(StatusArray != NULL) // ����ڴ�����Ƿ�ɹ�
    {
        // ��ȡϵͳ�����������״̬
        ArraySize = uxTaskGetSystemState((TaskStatus_t* )StatusArray,
                                        (UBaseType_t)ArraySize,
                                        (uint32_t*)&TotalRunTime);
        
        // ��ӡ������Ϣ��ͷ
        printf("TaskName\t\tPriority\t\tTaskNumber\t\t\r\n");
        
        // �����������񲢴�ӡ����Ϣ
        for(x = 0; x < ArraySize; x++)
        {
            printf("%s\t\t%d\t\t\t%d\t\t\t\r\n",
                   StatusArray[x].pcTaskName, // ��������
                   (int)StatusArray[x].uxCurrentPriority, // ��ǰ���ȼ�
                   (int)StatusArray[x].xTaskNumber); // ������
        }

    }
    // �ͷŷ�����ڴ�
    vPortFree(StatusArray);
}
/* USER CODE END Application */


/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * File Name          : freertos.c
 * Description        : Code for freertos applications
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2026 STMicroelectronics.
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
#include "main.h"
#include "task.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "rfm95.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define RFM95_NSS_GPIO_Port LORA_NSS_GPIO_Port
#define RFM95_NSS_Pin LORA_NSS_Pin
#define RFM95_NRST_GPIO_Port LORA_NRST_GPIO_Port
#define RFM95_NRST_Pin LORA_NRST_Pin

#define RFM95_DIO0_Pin LORA_DI0_Pin
#define RFM95_DIO1_Pin LORA_DIO1_Pin
#define RFM95_DIO5_Pin LORA_DIO5_Pin
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */
extern SPI_HandleTypeDef hspi1;
// Create the handle for the RFM95 module.
rfm95_handle_t rfm95_handle = {
    .spi_handle = &hspi1,
    .nss_port = RFM95_NSS_GPIO_Port,
    .nss_pin = RFM95_NSS_Pin,
    .nrst_port = RFM95_NRST_GPIO_Port,
    .nrst_pin = RFM95_NRST_Pin,
    .device_address = {0x00, 0x00, 0x00, 0x00},
    .application_session_key = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                                0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    .network_session_key = {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
                            0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    .receive_mode = RFM95_RECEIVE_MODE_NONE};
/* USER CODE END Variables */

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */
void rfm95TestTask() {

  // Initialise RFM95 module.
  if (!rfm95_init(&rfm95_handle)) {
    // printf("RFM95 init failed\n\r");
  }

  uint8_t data_packet[] = {0x01, 0x02, 0x03, 0x4};

  if (!rfm95_send_receive_cycle(&rfm95_handle, data_packet,
                                sizeof(data_packet))) {
    // printf("RFM95 send failed\n\r");
  } else {
    // printf("RFM95 send success\n\r");
  }
}

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin) {
  if (GPIO_Pin == RFM95_DIO0_Pin) {
    rfm95_on_interrupt(&rfm95_handle, RFM95_INTERRUPT_DIO0);
  } else if (GPIO_Pin == RFM95_DIO1_Pin) {
    rfm95_on_interrupt(&rfm95_handle, RFM95_INTERRUPT_DIO1);
  } else if (GPIO_Pin == RFM95_DIO5_Pin) {
    rfm95_on_interrupt(&rfm95_handle, RFM95_INTERRUPT_DIO5);
  }
}
/* USER CODE END Application */

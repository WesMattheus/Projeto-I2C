/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
typedef enum {
    STATE_IDLE,
    STATE_WAIT_TX_CTRL,
    STATE_WAIT_RX_DATA,
    STATE_WAIT_TX_DAC
} I2C_State;
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
/* Endereço I2C do PCF8591: 0x48 deslocado 1 bit à esquerda (0x90) */
#define PCF8591_ADDR (0x48 << 1)
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
I2C_HandleTypeDef hi2c1;
UART_HandleTypeDef huart2;

/* USER CODE BEGIN PV */
char rx_char;
char rx_buffer[50];
uint8_t rx_index = 0;

uint8_t i2c_tx_buf[2];
uint8_t i2c_rx_buf[2];
uint8_t current_channel = 0;
uint8_t current_dac_val = 0;

volatile I2C_State i2c_state = STATE_IDLE;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_I2C1_Init(void);
static void MX_USART2_UART_Init(void);
/* USER CODE BEGIN PFP */
void Process_Command(void);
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
  MX_I2C1_Init();
  MX_USART2_UART_Init();

  /* USER CODE BEGIN 2 */
  // Inicia a recepção do primeiro caractere via UART por interrupção
  HAL_UART_Receive_IT(&huart2, (uint8_t*)&rx_char, 1);

  // Mensagem inicial no terminal
  char *start_msg = "Sistema Inicializado. Aguardando comandos...\r\n";
  HAL_UART_Transmit(&huart2, (uint8_t*)start_msg, strlen(start_msg), 100);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
    // O loop infinito permanece vazio pois tudo é tratado nas interrupções (Callbacks)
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
  if (HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 1;
  RCC_OscInitStruct.PLL.PLLN = 10;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV7;
  RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV2;
  RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;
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
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief I2C1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C1_Init(void)
{
  hi2c1.Instance = I2C1;
  hi2c1.Init.Timing = 0x10D19CE4;
  hi2c1.Init.OwnAddress1 = 0;
  hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c1.Init.OwnAddress2 = 0;
  hi2c1.Init.OwnAddress2Masks = I2C_OA2_NOMASK;
  hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Analogue filter
  */
  if (HAL_I2CEx_ConfigAnalogFilter(&hi2c1, I2C_ANALOGFILTER_ENABLE) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Digital filter
  */
  if (HAL_I2CEx_ConfigDigitalFilter(&hi2c1, 0) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief USART2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART2_UART_Init(void)
{
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 115200;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  huart2.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  huart2.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
}

/* USER CODE BEGIN 4 */

/**
  * @brief Processa o buffer de recepção da UART e aciona o barramento I2C
  */
void Process_Command(void)
{
    // Byte de Controle PCF8591: Bit 6 (Ativar Saída Analógica = 1) -> 0x40.

    if (strncmp(rx_buffer, "Read_AIN0", 9) == 0) {
        current_channel = 0;
        i2c_tx_buf[0] = 0x40 | 0x00; // Habilita DAC e seleciona AIN0
        i2c_state = STATE_WAIT_TX_CTRL;
        HAL_I2C_Master_Transmit_IT(&hi2c1, PCF8591_ADDR, i2c_tx_buf, 1);
    }
    else if (strncmp(rx_buffer, "Read_AIN1", 9) == 0) {
        current_channel = 1;
        i2c_tx_buf[0] = 0x40 | 0x01; // Habilita DAC e seleciona AIN1
        i2c_state = STATE_WAIT_TX_CTRL;
        HAL_I2C_Master_Transmit_IT(&hi2c1, PCF8591_ADDR, i2c_tx_buf, 1);
    }
    else if (strncmp(rx_buffer, "Read_AIN3", 9) == 0) {
        current_channel = 3;
        i2c_tx_buf[0] = 0x40 | 0x03; // Habilita DAC e seleciona AIN3
        i2c_state = STATE_WAIT_TX_CTRL;
        HAL_I2C_Master_Transmit_IT(&hi2c1, PCF8591_ADDR, i2c_tx_buf, 1);
    }
    else if (strncmp(rx_buffer, "Set_DAC_", 8) == 0) {
        int val = 0;
        sscanf(rx_buffer, "Set_DAC_%d", &val);
        if (val >= 0 && val <= 255) {
            current_dac_val = (uint8_t)val;
            i2c_tx_buf[0] = 0x40;             // Controle: Habilita DAC
            i2c_tx_buf[1] = current_dac_val;  // Dado analógico a ser gerado
            i2c_state = STATE_WAIT_TX_DAC;
            HAL_I2C_Master_Transmit_IT(&hi2c1, PCF8591_ADDR, i2c_tx_buf, 2);
        } else {
            char *err = "Valor DAC deve ser entre 0 e 255\r\n";
            HAL_UART_Transmit(&huart2, (uint8_t*)err, strlen(err), 100);
        }
    }
    else {
        char *err = "Comando Invalido\r\n";
        HAL_UART_Transmit(&huart2, (uint8_t*)err, strlen(err), 100);
    }
}

/**
  * @brief Callback de interrupção da recepção UART
  */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART2) {
        // Verifica se é final de linha/comando
        if (rx_char == '\n' || rx_char == '\r') {
            if (rx_index > 0) {
                rx_buffer[rx_index] = '\0'; // Finaliza string
                Process_Command();
                rx_index = 0;               // Reseta índice
            }
        } else {
            // Previne estouro de buffer
            if (rx_index < sizeof(rx_buffer) - 1) {
                rx_buffer[rx_index++] = rx_char;
            }
        }

        // Rearma a escuta da UART para o próximo caractere
        HAL_UART_Receive_IT(&huart2, (uint8_t*)&rx_char, 1);
    }
}

/**
  * @brief Callback de interrupção I2C (Transmissão Concluída)
  */
void HAL_I2C_MasterTxCpltCallback(I2C_HandleTypeDef *hi2c)
{
    if (hi2c->Instance == I2C1) {
        if (i2c_state == STATE_WAIT_TX_CTRL) {
            i2c_state = STATE_WAIT_RX_DATA;
            // Lê 2 bytes (o primeiro byte lido no PCF8591 é a conversão do ciclo anterior)
            HAL_I2C_Master_Receive_IT(&hi2c1, PCF8591_ADDR, i2c_rx_buf, 2);
        }
        else if (i2c_state == STATE_WAIT_TX_DAC) {
            i2c_state = STATE_IDLE;
            char msg[50];
            sprintf(msg, "Valor do DAC: %d\r\n", current_dac_val);
            HAL_UART_Transmit(&huart2, (uint8_t*)msg, strlen(msg), 100);
        }
    }
}

/**
  * @brief Callback de interrupção I2C (Recepção Concluída)
  */
void HAL_I2C_MasterRxCpltCallback(I2C_HandleTypeDef *hi2c)
{
    if (hi2c->Instance == I2C1) {
        if (i2c_state == STATE_WAIT_RX_DATA) {
            i2c_state = STATE_IDLE;
            char msg[50];
            // Utiliza i2c_rx_buf[1], que é a leitura imediata/nova do sensor
            sprintf(msg, "AIN%d: %d\r\n", current_channel, i2c_rx_buf[1]);
            HAL_UART_Transmit(&huart2, (uint8_t*)msg, strlen(msg), 100);
        }
    }
}

/**
  * @brief Callback de erros da I2C
  */
void HAL_I2C_ErrorCallback(I2C_HandleTypeDef *hi2c)
{
    if (hi2c->Instance == I2C1) {
        i2c_state = STATE_IDLE;
        char *err = "Erro de Comunicacao I2C\r\n";
        HAL_UART_Transmit(&huart2, (uint8_t*)err, strlen(err), 100);
    }
}
/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

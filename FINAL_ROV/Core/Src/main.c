/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
#include "main.h"
#include "usb_device.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <string.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

#define THRUSTER_PWM_MAX     	1900  	// Full Forward (100)
#define THRUSTER_PWM_NEUTRAL 	1500  	// Stop (0)
#define THRUSTER_PWM_MIN     	1100  	// Full Reverse (-100)

// Handle movements
#define HORIZONTAL				    1
#define ROTATION_LEFT			    2
#define ROTATION_RIGHT		    	3
#define LATERAL_LEFT			    4
#define LATERAL_RIGHT			    5
#define VERTICAL				    4
#define HORSE					    5
#define ROLL_LEFT				    6
#define ROLL_RIGHT				    7

// Handle turning ON & OFF for all grippers
#define GRIPPER_1_OFF			    1
#define GRIPPER_1_ON			    1
#define GRIPPER_2_OFF			    2
#define GRIPPER_2_ON			    3
#define GRIPPER_3_OFF			    4
#define GRIPPER_3_ON			    5
#define GRIPPER_4_OFF			    6
#define GRIPPER_4_ON			    7
#define GRIPPER_5_OFF			    8
#define GRIPPER_5_ON			    9

// Srevo Config
#define SERVO_IP					1

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
TIM_HandleTypeDef htim1;
TIM_HandleTypeDef htim2;
TIM_HandleTypeDef htim3;
TIM_HandleTypeDef htim4;

/* USER CODE BEGIN PV */
extern volatile int receivedData[5]; // Access numbers from usbd_cdc_if.c
uint8_t current_angle = 90; 	// Start at center
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_TIM2_Init(void);
static void MX_TIM3_Init(void);
static void MX_TIM4_Init(void);
static void MX_TIM1_Init(void);
/* USER CODE BEGIN PFP */

//static void send_test_data(void);

// Handle thrusters
static uint16_t mapThrusterValue(int8_t input);
static void stopHorizontal(void);
static void stopVertical(void);
static void forwad_backward(int8_t value);
static void lateral_LEFT(int8_t value);
static void lateral_RIGHT(int8_t value);
static void rotation_LEFT(int8_t value);
static void rotation_RIGHT(int8_t value);
static void up_down(int8_t value);
static void roll_LEFT(int8_t value);
static void roll_RIGHT(int8_t value);
static void horse(int8_t value);

// Handle mechanism
static void trialHandleGrippers(int8_t status);
//static void SetServoAngle(int8_t angle);
//static void set_servo_angle(uint8_t angle);


void Servo_Write(uint8_t angle,uint8_t servo);
void Process_Servo_Data(uint8_t received_data);
void Process_DC_Motors(uint8_t dir_motor, uint8_t speed_motor);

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
  MX_USB_DEVICE_Init();
  MX_TIM2_Init();
  MX_TIM3_Init();
  MX_TIM4_Init();
  MX_TIM1_Init();
  /* USER CODE BEGIN 2 */
  __HAL_TIM_MOE_ENABLE(&htim1);
  // Start PWM on all channels of TIM2
//  HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_2N);
  HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_3);


  // Start PWM on all channels of TIM2
  HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1);
  HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_2);
  HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_3);
  HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_4);

  // Start PWM on all channels of TIM3
  HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
  HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_2);
  HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_3);
  HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_4);

  // Start PWM on a channel of TIM4
  HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_1);
  HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_2);
  HAL_TIM_PWM_Start(&htim4, TIM_CHANNEL_3);


  Servo_Write(90,SERVO_IP);
  Servo_Write(60,SERVO_1_MECHANISM);
//  Servo_Write(60,SERVO_2_MECHANISM);

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */

	// Handle horizontal movements
	if (receivedData[0] == HORIZONTAL && receivedData[1] != 0) forwad_backward(receivedData[1]);
	else if (receivedData[0] == ROTATION_LEFT && receivedData[1] != 0) rotation_LEFT(receivedData[1]);
	else if (receivedData[0] == ROTATION_RIGHT && receivedData[1] != 0) rotation_RIGHT(receivedData[1]);
	else if (receivedData[0] == LATERAL_LEFT && receivedData[1] != 0) lateral_LEFT(receivedData[1]);
	else if (receivedData[0] == LATERAL_RIGHT && receivedData[1] != 0) lateral_RIGHT(receivedData[1]);
	else stopHorizontal();

	// Handle vertical movements
	if (receivedData[2] == VERTICAL && receivedData[3] != 0) up_down(receivedData[3]);
	else if (receivedData[2] == HORSE && receivedData[3] != 0) horse(receivedData[3]);
	else if (receivedData[2] == ROLL_LEFT && receivedData[3] != 0) roll_LEFT(receivedData[3]);
	else if (receivedData[2] == ROLL_RIGHT && receivedData[3] != 0) roll_RIGHT(receivedData[3]);
	else stopVertical();

	// Handle Mechanisms
	trialHandleGrippers(receivedData[4]);

	// Handle DC motor
	Process_DC_Motors(receivedData[4]);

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
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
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
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_USB;
  PeriphClkInit.UsbClockSelection = RCC_USBCLKSOURCE_PLL_DIV1_5;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief TIM1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM1_Init(void)
{

  /* USER CODE BEGIN TIM1_Init 0 */

  /* USER CODE END TIM1_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};
  TIM_BreakDeadTimeConfigTypeDef sBreakDeadTimeConfig = {0};

  /* USER CODE BEGIN TIM1_Init 1 */

  /* USER CODE END TIM1_Init 1 */
  htim1.Instance = TIM1;
  htim1.Init.Prescaler = 71;
  htim1.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim1.Init.Period = 20000-1;
  htim1.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim1.Init.RepetitionCounter = 0;
  htim1.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim1) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim1, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_Init(&htim1) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim1, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = 0;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCNPolarity = TIM_OCNPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  sConfigOC.OCIdleState = TIM_OCIDLESTATE_RESET;
  sConfigOC.OCNIdleState = TIM_OCNIDLESTATE_RESET;
  if (HAL_TIM_PWM_ConfigChannel(&htim1, &sConfigOC, TIM_CHANNEL_2) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_ConfigChannel(&htim1, &sConfigOC, TIM_CHANNEL_3) != HAL_OK)
  {
    Error_Handler();
  }
  sBreakDeadTimeConfig.OffStateRunMode = TIM_OSSR_DISABLE;
  sBreakDeadTimeConfig.OffStateIDLEMode = TIM_OSSI_DISABLE;
  sBreakDeadTimeConfig.LockLevel = TIM_LOCKLEVEL_OFF;
  sBreakDeadTimeConfig.DeadTime = 0;
  sBreakDeadTimeConfig.BreakState = TIM_BREAK_DISABLE;
  sBreakDeadTimeConfig.BreakPolarity = TIM_BREAKPOLARITY_HIGH;
  sBreakDeadTimeConfig.AutomaticOutput = TIM_AUTOMATICOUTPUT_DISABLE;
  if (HAL_TIMEx_ConfigBreakDeadTime(&htim1, &sBreakDeadTimeConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM1_Init 2 */

  /* USER CODE END TIM1_Init 2 */
  HAL_TIM_MspPostInit(&htim1);

}

/**
  * @brief TIM3 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM3_Init(void)
{

  /* USER CODE BEGIN TIM3_Init 0 */

  /* USER CODE END TIM3_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};

  /* USER CODE BEGIN TIM3_Init 1 */

  /* USER CODE END TIM3_Init 1 */
  htim3.Instance = TIM3;
  htim3.Init.Prescaler = 71;
  htim3.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim3.Init.Period = 20000;
  htim3.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim3.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim3) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim3, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_Init(&htim3) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim3, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = 0;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  if (HAL_TIM_PWM_ConfigChannel(&htim3, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.Pulse = 1500;
  if (HAL_TIM_PWM_ConfigChannel(&htim3, &sConfigOC, TIM_CHANNEL_2) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_ConfigChannel(&htim3, &sConfigOC, TIM_CHANNEL_3) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.Pulse = 0;
  if (HAL_TIM_PWM_ConfigChannel(&htim3, &sConfigOC, TIM_CHANNEL_4) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM3_Init 2 */

  /* USER CODE END TIM3_Init 2 */
  HAL_TIM_MspPostInit(&htim3);

}

/**
  * @brief TIM4 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM4_Init(void)
{

  /* USER CODE BEGIN TIM4_Init 0 */

  /* USER CODE END TIM4_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};

  /* USER CODE BEGIN TIM4_Init 1 */

  /* USER CODE END TIM4_Init 1 */
  htim4.Instance = TIM4;
  htim4.Init.Prescaler = 71;
  htim4.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim4.Init.Period = 20000-1;
  htim4.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim4.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim4) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim4, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_Init(&htim4) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim4, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = 0;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  if (HAL_TIM_PWM_ConfigChannel(&htim4, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_ConfigChannel(&htim4, &sConfigOC, TIM_CHANNEL_2) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_ConfigChannel(&htim4, &sConfigOC, TIM_CHANNEL_3) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM4_Init 2 */

  /* USER CODE END TIM4_Init 2 */
  HAL_TIM_MspPostInit(&htim4);

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
/* USER CODE BEGIN MX_GPIO_Init_1 */
/* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13|GPIO_PIN_14|GPIO_PIN_15, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4|GPIO_PIN_5|GPIO_PIN_8|GPIO_PIN_9
                          |GPIO_PIN_15, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_10|GPIO_PIN_15|GPIO_PIN_3|GPIO_PIN_4
                          |GPIO_PIN_5|GPIO_PIN_9, GPIO_PIN_RESET);

  /*Configure GPIO pins : PC13 PC14 PC15 */
  GPIO_InitStruct.Pin = GPIO_PIN_13|GPIO_PIN_14|GPIO_PIN_15;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : PA4 PA5 PA8 PA9
                           PA15 */
  GPIO_InitStruct.Pin = GPIO_PIN_4|GPIO_PIN_5|GPIO_PIN_8|GPIO_PIN_9
                          |GPIO_PIN_15;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : PB10 PB15 PB3 PB4
                           PB5 PB9 */
  GPIO_InitStruct.Pin = GPIO_PIN_10|GPIO_PIN_15|GPIO_PIN_3|GPIO_PIN_4
                          |GPIO_PIN_5|GPIO_PIN_9;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

/* USER CODE BEGIN MX_GPIO_Init_2 */
/* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

//static void send_test_data(void) {
//    char test_data[] = "Hello From STM32\n";
//    CDC_Transmit_FS((uint8_t*)test_data, strlen(test_data));
//}

uint16_t mapThrusterValue(int8_t input) {
	return (uint16_t)((input + 100) * (float)(THRUSTER_PWM_MAX - THRUSTER_PWM_MIN) / 50.0 + THRUSTER_PWM_MIN);
}

static void stopHorizontal(void) {
	__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, mapThrusterValue(0));
	__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_2, mapThrusterValue(0));
	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, mapThrusterValue(0));
	__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_4, mapThrusterValue(0));
}

static void stopVertical(void) {
	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, mapThrusterValue(0));
	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, mapThrusterValue(0));
	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, mapThrusterValue(0));
//	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, mapThrusterValue(0));
}

static void forwad_backward(int8_t value) {
	__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, mapThrusterValue(-value));
	__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_2, mapThrusterValue(-value));
	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, mapThrusterValue(-value));
	__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_4, mapThrusterValue(-value));
}

static void lateral_LEFT(int8_t value) {
//	int8_t reverse = -value;

	// Left movement
	__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, mapThrusterValue(value));
	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, mapThrusterValue(value));
	__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_2, mapThrusterValue(100-value));
	__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_4, mapThrusterValue(100-value));

}
static void lateral_RIGHT(int8_t value) {
	// Right movement
	__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, mapThrusterValue(100+value));
	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, mapThrusterValue(100+value));
	__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_2, mapThrusterValue(value));
	__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_4, mapThrusterValue(value));
}


static void rotation_LEFT(int8_t value) {
	// Rotation left movement
	__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, mapThrusterValue(value));
	__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_4, mapThrusterValue(value));
	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, mapThrusterValue(-value));
	__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_2, mapThrusterValue(-value));
}

static void rotation_RIGHT(int8_t value) {
// Rotation right movement
	__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, mapThrusterValue(-value));
	__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_4, mapThrusterValue(-value));
	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_4, mapThrusterValue(value));
	__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_2, mapThrusterValue(value));
}

static void up_down(int8_t value) {
	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, mapThrusterValue(-value));
	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, mapThrusterValue(-value));
}

static void roll_LEFT(int8_t value) {
	// Roll right movement
	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, mapThrusterValue(-value));
	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, mapThrusterValue(value));
}

static void roll_RIGHT(int8_t value) {
	// Roll left movement
	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, mapThrusterValue(value));
	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, mapThrusterValue(-value));
}

static void horse(int8_t value) {
	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, mapThrusterValue(value));
}

static void trialHandleGrippers(int8_t status) {
	switch (status) {
	case GRIPPER_1_OFF:
		HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET);
		break;
	case GRIPPER_1_ON:
		HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET);
		break;
	case GRIPPER_2_OFF:
		HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);
		break;
	case GRIPPER_2_ON:
		HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET);
		break;
	case GRIPPER_3_OFF:
		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_4, GPIO_PIN_RESET);
		break;
	case GRIPPER_3_ON:
		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_4, GPIO_PIN_SET);
		break;
	case GRIPPER_4_OFF:
		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_5, GPIO_PIN_RESET);
		break;
	case GRIPPER_4_ON:
		HAL_GPIO_WritePin(GPIOB, GPIO_PIN_5, GPIO_PIN_SET);
		break;
	case GRIPPER_5_OFF:
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_14, GPIO_PIN_RESET);
		break;
	case GRIPPER_5_ON:
		HAL_GPIO_WritePin(GPIOC, GPIO_PIN_14, GPIO_PIN_SET);
		break;
	default:
		break;
	}
}

//
//static void set_servo_angle(uint8_t angle) {
//
////    if (command == 7 && current_servo_angle < 180) {
////    	current_servo_angle += 10;
////    } else if (command == 8 && current_servo_angle > 0) {
////    	current_servo_angle -= 10;
////    }
//

//    // Convert angle (0-180°) to pulse width (1000-2000)   -- 500us 2500us
//    uint16_t pulse = 1000 + ((angle * 1000) / 180);
//    __HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_1, pulse);
//}

//char current_angle = 90; // Start at center
//void Process_Servo_Data(uint8_t received_data)
void Servo_Write(uint8_t angle , uint8_t servo) {
    if (angle < 0) angle = 0;
    if (angle > 180) angle = 180;

    int pulse = (90+ ((angle * 500) / 30));
    switch(servo)
    {
    case SERVO_IP:
    	__HAL_TIM_SET_COMPARE(&htim4, TIM_CHANNEL_2, pulse);  // Set PWM width
    	break;
    default:
    	break;
    }
}

void Process_Servo_Data(uint8_t received_data) {
	if (received_data >= 81 && received_data <= 89){
		uint8_t angle = received_data % 80;
		angle = (angle * 10) + 90;

		Servo_Write(angle , SERVO_IP);
	}
	else if (received_data >= 91 && received_data <= 99){
		uint8_t angle = received_data % 90;
		angle = 90 - (angle * 10);

		Servo_Write(angle , SERVO_IP);
	}
	else if (received_data == 80 || received_data == 90) {
		Servo_Write(90 , SERVO_IP);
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

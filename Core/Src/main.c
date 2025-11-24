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

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "stm32f4xx_hal.h"
#include <global.h>

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */




//volatile uint8_t adc_ready = 0;  // Flag : données ADC prêtes

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
ADC_HandleTypeDef hadc2;
DMA_HandleTypeDef hdma_adc2;

I2C_HandleTypeDef hi2c1;

TIM_HandleTypeDef htim3;
TIM_HandleTypeDef htim6;
TIM_HandleTypeDef htim7;

/* USER CODE BEGIN PV */

uint8_t idle_pending = 1;
/* ADC and actuator handling flags */
volatile uint8_t adc_ready = 0; /* set in ADC callback */
volatile uint8_t anomaly_flag = 0; /* 1 when any critical anomaly present */
uint32_t anomaly_blink_ts = 0;

/* EXTI debounce */
static uint32_t last_exti_tick = 0;
#define EXTI_DEBOUNCE_MS 150

/* thresholds for anomaly (tweak as needed) */
#define WATER_CRITICAL 10
#define HUMIDITY_CRITICAL 80
#define TEMP_CRITICAL (diagnostics_temp_range[1] + 10)


/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_DMA_Init(void);
static void MX_ADC2_Init(void);
static void MX_TIM7_Init(void);
static void MX_I2C1_Init(void);
static void MX_TIM3_Init(void);
static void MX_TIM6_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

// scenario 1
void begin_diagnostics()
{
	HAL_ADC_Start_DMA(&hadc2, (uint32_t*)adc_buffer, 4);

	char output_buffer[16];
	  HD44780_Clear();
	  HD44780_SetCursor(0,0);
	  HD44780_PrintStr("Verification");
	  HD44780_SetCursor(0,1);
	  HD44780_PrintStr("systeme");
	  HAL_Delay(2000);

	// temperature sensor test *******************************************
	  HD44780_Clear();
	  HD44780_SetCursor(0,0);
	  sprintf(output_buffer, "Temp: %i C", temperature);
	  HD44780_PrintStr(output_buffer);

	  HAL_Delay(2000);
	  if(temperature < diagnostics_temp_range[0] ||
			  temperature > diagnostics_temp_range[1])
	  {
		  HD44780_Clear();
		  HD44780_SetCursor(0,0);
		  HD44780_PrintStr("temp val is");
		  HD44780_SetCursor(0,1);
		  HD44780_PrintStr("abnormal");
		  HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
		  HAL_Delay(500);
		  HAL_TIM_PWM_Stop(&htim3, TIM_CHANNEL_1);

	  }
	  else{
		  HD44780_Clear();
		  HD44780_SetCursor(0,0);
		  HD44780_PrintStr("temp OK");
		  HAL_Delay(2000);
	  }

	// water sensor test ***********************************************
	  HD44780_Clear();
	  HD44780_SetCursor(0,0);
	  sprintf(output_buffer, "Water: %i", water_level_pct);
	  HD44780_PrintStr(output_buffer);

	  HAL_Delay(2000);
	  if(water_level_pct < diagnostics_water_level_range[0] ||
			  water_level_pct > diagnostics_water_level_range[1])
	  {
		  HD44780_Clear();
		  HD44780_SetCursor(0,0);
		  HD44780_PrintStr("water val is");
		  HD44780_SetCursor(0,1);
		  HD44780_PrintStr("abnormal");
		  HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
		  HAL_Delay(500);
		  HAL_TIM_PWM_Stop(&htim3, TIM_CHANNEL_1);
	  }
	  else{
		  HD44780_Clear();
		  HD44780_SetCursor(0,0);
		  HD44780_PrintStr("water OK");
		  HAL_Delay(2000);
	  }

		// light sensor test ***********************************************
		  HD44780_Clear();
		  HD44780_SetCursor(0,0);
		  sprintf(output_buffer, "light: %i%", light_pct);
		  HD44780_PrintStr(output_buffer);

		  HAL_Delay(2000);
		  if(light_pct < diagnostics_light_range[0] ||
				  light_pct > diagnostics_light_range[1])
		  {
			  HD44780_Clear();
			  HD44780_SetCursor(0,0);
			  HD44780_PrintStr("light val is");
			  HD44780_SetCursor(0,1);
			  HD44780_PrintStr("abnormal");
			  HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
			  HAL_Delay(500);
			  HAL_TIM_PWM_Stop(&htim3, TIM_CHANNEL_1);
		  }
		  else{
			  HD44780_Clear();
			  HD44780_SetCursor(0,0);
			  HD44780_PrintStr("light OK");
			  HAL_Delay(2000);
		  }

			// humidity sensor test ***********************************************
			  HD44780_Clear();
			  HD44780_SetCursor(0,0);
			  sprintf(output_buffer, "humidity: %i%", humidity_pct);
			  HD44780_PrintStr(output_buffer);

			  HAL_Delay(2000);
			  if(humidity_pct < diagnostics_humidity_range[0] ||
					  humidity_pct > diagnostics_humidity_range[1])
			  {
				  HD44780_Clear();
				  HD44780_SetCursor(0,0);
				  HD44780_PrintStr("humidity val is");
				  HD44780_SetCursor(0,1);
				  HD44780_PrintStr("abnormal");
				  HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
				  HAL_Delay(500);
				  HAL_TIM_PWM_Stop(&htim3, TIM_CHANNEL_1);
			  }
			  else{
				  HD44780_Clear();
				  HD44780_SetCursor(0,0);
				  HD44780_PrintStr("humidity OK");
				  HAL_Delay(2000);
			  }

			  //fan test **************************************************
			  HD44780_Clear();
			  HAL_Delay(1000);
			  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET);
			  HAL_Delay(2000);
			  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);
			  HD44780_SetCursor(0,0);
			  HD44780_PrintStr("Fan OK");
			  HAL_Delay(2000);

			  //pump test **************************************************
			  HD44780_Clear();
			  HAL_Delay(1000);
			  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET);
			  HAL_Delay(2000);
			  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET);
			  HD44780_SetCursor(0,0);
			  HD44780_PrintStr("Pump OK");


			  HAL_Delay(2000);

	  //buzzer test **************************************************
	  HD44780_Clear();
	  HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
	  HAL_Delay(1000);
	  HAL_TIM_PWM_Stop(&htim3, TIM_CHANNEL_1);
	  HD44780_SetCursor(0,0);
	  HD44780_PrintStr("Buzzer OK");
	  HAL_Delay(2000);










	  //End of diagnostics
	  HD44780_Clear();
	  HD44780_SetCursor(0,0);
	  HD44780_PrintStr("Diagnostic");
	  HD44780_SetCursor(0,1);
	  HD44780_PrintStr("termine");
	  HAL_Delay(2000);
	  HD44780_Clear();



}

void idle_output()
{
	  HD44780_Clear();
	  HD44780_SetCursor(0,0);
	  HD44780_PrintStr("Surveillance");
	  HD44780_SetCursor(10,1);
	  HD44780_PrintStr("Active");
	  HAL_Delay(2000);
}





void buzzer_beep(uint16_t duration_ms)
{
    uint32_t end = HAL_GetTick() + duration_ms;

    while (HAL_GetTick() < end)
    {
        HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_1);
        HAL_Delay(1);
    }
}


// TODO: edit with humidity and light sensors
void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef* hadc)
{

  if (hadc->Instance == ADC2)
  {

	water_reading = adc_buffer[0];
    water_level_pct = (adc_buffer[0] * 100.0f) / 4095.0f;


    temperature_reading = adc_buffer[1];
    temperature     = (adc_buffer[1] * 3.3f / 4095.0f) * 100.0f;



    light_reading = adc_buffer[2];
    light_pct = 100 - ((adc_buffer[2] * 100.0f) / 4095.0f);


    humidity_reading = adc_buffer[3];
    humidity_pct = 100 - ((adc_buffer[3] * 100.0f) / 4095.0f);

    /* signal main loop to process the new values and update LCD */
    adc_ready = 1;


  }

}


// timer interrupt function
// TODO: edit with pump
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	if (htim->Instance == TIM6)
	    {
	        // TIM6: Déclenchement ADC toutes les 100ms
	        HAL_ADC_Start_DMA(&hadc2, (uint32_t*)adc_buffer, 4);
	    }
	else if (htim->Instance == TIM7)
    {
        // Stop the pump
        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(GPIOD, LED_RED_Pin, GPIO_PIN_RESET);
        pump_on = 0;
        if(!fan_on && !pump_on)
        	HAL_TIM_PWM_Stop(&htim3, TIM_CHANNEL_1);

        // Stop the timer (optional for tim7?)
        HAL_TIM_Base_Stop_IT(htim);
    }
}

void begin_emergency()
{
	  HD44780_Init(2);
	  HD44780_Backlight();
	  HD44780_Clear();
	  HD44780_SetCursor(0,0);
	  HD44780_PrintStr("Emergency");
	  HD44780_SetCursor(0,1);
	  HD44780_PrintStr("Active");
	  HAL_Delay(2000);


	  HAL_ADC_Start_DMA(&hadc2, (uint32_t*)adc_buffer, 4);

	  if (water_level_pct < water_threshhold && !pump_on)
	  {
		  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET);  // Pump ON

		  //RED led visual feedback
		  HAL_GPIO_WritePin(GPIOD, LED_RED_Pin, GPIO_PIN_SET);

		  //buzzer audio feedback
		  HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);


		  pump_on = 1;

		  __HAL_TIM_SET_COUNTER(&htim7, 0);  // Reset TIM7
		  HAL_TIM_Base_Start_IT(&htim7);  // Start TIM7 for auto-stop
	  }

	  // Fan: activate if temperature high
	  if (temperature > temperature_threshhold && !fan_on)
	  {
		  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET);  // Fan ON
		  HAL_GPIO_WritePin(GPIOD, LED_BLUE_Pin, GPIO_PIN_SET);  // Blue LED ON (fan indicator)

		  //buzzer audio feedback
		  HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
		  fan_on = 1;

	  }


	  //TODO: edit with fan
	  while (temperature > temperature_threshhold)
	  {
		  HAL_ADC_Start_DMA(&hadc2, (uint32_t*)adc_buffer, 4);
	  }

	  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);  // Fan OFF
	  HAL_GPIO_WritePin(GPIOD, LED_BLUE_Pin, GPIO_PIN_RESET); // Blue LED OFF
	  fan_on = 0;


	  if(!fan_on && !pump_on)
		  HAL_TIM_PWM_Stop(&htim3, TIM_CHANNEL_1);


}


// TODO: edit with buttons, pump and fan
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{

  uint32_t now = HAL_GetTick();

  /* simple debounce: ignore interrupts that occur very close together */
  if ((now - last_exti_tick) < EXTI_DEBOUNCE_MS)
  {
    return;
  }
  last_exti_tick = now;

  /* Confirm pin is actually high before changing mode (avoid spurious IRQ) */
  if (GPIO_Pin == GPIO_PIN_10)  /* Emergency Button on PB10 */
  {
    if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_10) == GPIO_PIN_SET)
    {
      mode = EMERGENCY_MODE;
    }
  }
  else if (GPIO_Pin == GPIO_PIN_11) /* Diagnostics Button on PB11 */
  {
    if (HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_11) == GPIO_PIN_SET)
    {
      mode = DIAGNOSTICS_MODE;
    }
  }
}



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
  MX_DMA_Init();
  MX_ADC2_Init();
  MX_TIM7_Init();
  MX_I2C1_Init();
  MX_TIM3_Init();
  MX_TIM6_Init();
  /* USER CODE BEGIN 2 */

  HAL_ADC_Start_DMA(&hadc2, (uint32_t*)adc_buffer, 4);
  HAL_TIM_Base_Start_IT(&htim6);
  HAL_GPIO_WritePin(GPIOD, LED_GREEN_Pin, GPIO_PIN_SET);



  HD44780_Init(2);
  HD44780_Clear();
  HD44780_Backlight();
  HD44780_SetCursor(0,0);
  HD44780_PrintStr("Demarrage...");
  HAL_Delay(1000);








  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */

  while (1)
  {


	  /* USER CODE BEGIN WHILE */


    /* Process ADC results and control actuators (non-blocking) */
    if (adc_ready)
    {
      char line1[17];
      char line2[17];

      /* update LCD (safe in main context) */
      /* Debug indicator: set orange LED while updating LCD to observe activity */
      HAL_GPIO_WritePin(GPIOD, LED_ORANGE_Pin, GPIO_PIN_SET);
      HD44780_Clear();
      /* tiny delay to give HD44780 controller/I2C a moment */
      HAL_Delay(20);
      snprintf(line1, sizeof(line1), "W:%d%% T:%dC", water_level_pct, temperature);
      snprintf(line2, sizeof(line2), "H:%d%% L:%d%%", humidity_pct, light_pct);
      HD44780_SetCursor(0,0);
      HD44780_PrintStr(line1);
      HD44780_SetCursor(0,1);
      HD44780_PrintStr(line2);
      /* done updating LCD: clear debug indicator */
      HAL_GPIO_WritePin(GPIOD, LED_ORANGE_Pin, GPIO_PIN_RESET);

      /* Pump control: if water low -> start pump and TIM7 for auto-stop */
      if (water_level_pct < water_threshhold && !pump_on)
      {
        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET);
        HAL_GPIO_WritePin(GPIOD, LED_RED_Pin, GPIO_PIN_SET);
        HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1); /* buzzer */
        pump_on = 1;
        /*__HAL_TIM_SET_COUNTER(&htim7, 0);
        HAL_TIM_Base_Start_IT(&htim7);*/
      }

      /* Fan control: temp above threshold -> fan on; else off */
      if (temperature > temperature_threshhold)
      {
        if (!fan_on)
        {
          HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET);
          HAL_GPIO_WritePin(GPIOD, LED_BLUE_Pin, GPIO_PIN_SET);
          HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1); /* short feedback */
          fan_on = 1;
        }
      }
      else
      {
        if (fan_on)
        {
          HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);
          HAL_GPIO_WritePin(GPIOD, LED_BLUE_Pin, GPIO_PIN_RESET);
          fan_on = 0;
        }
      }

      /* Lighting control: low light -> LED_ORANGE on (soft: could be PWM) */
      if (light_pct < diagnostics_light_range[0])
      {
        HAL_GPIO_WritePin(GPIOD, LED_ORANGE_Pin, GPIO_PIN_SET);
      }
      else
      {
        HAL_GPIO_WritePin(GPIOD, LED_ORANGE_Pin, GPIO_PIN_RESET);
      }

      /* Normal operation LED */
      if (!pump_on && !fan_on)
        HAL_GPIO_WritePin(GPIOD, LED_GREEN_Pin, GPIO_PIN_SET);
      else
        HAL_GPIO_WritePin(GPIOD, LED_GREEN_Pin, GPIO_PIN_RESET);

      /* Check critical anomalies */
      anomaly_flag = 0;
      if (water_level_pct < WATER_CRITICAL)
      {
        anomaly_flag = 1;
        /* show anomaly on LCD with debug LED */
        HAL_GPIO_WritePin(GPIOD, LED_ORANGE_Pin, GPIO_PIN_SET);
        HD44780_Clear();
        HAL_Delay(20);
        HD44780_SetCursor(0,0);
        HD44780_PrintStr("Alerte: Niveau d'eau");
        HD44780_SetCursor(0,1);
        HD44780_PrintStr("critique !");
        HAL_GPIO_WritePin(GPIOD, LED_ORANGE_Pin, GPIO_PIN_RESET);
        HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1); /* buzzer on */
      }
      else if (temperature > TEMP_CRITICAL)
      {
        anomaly_flag = 1;
        HAL_GPIO_WritePin(GPIOD, LED_ORANGE_Pin, GPIO_PIN_SET);
        HD44780_Clear();
        HAL_Delay(20);
        HD44780_SetCursor(0,0);
        HD44780_PrintStr("Alerte: Temp trop");
        HD44780_SetCursor(0,1);
        HD44780_PrintStr("elevee !");
        HAL_GPIO_WritePin(GPIOD, LED_ORANGE_Pin, GPIO_PIN_RESET);
        HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
      }
      else if (humidity_pct > HUMIDITY_CRITICAL)
      {
        anomaly_flag = 1;
        HAL_GPIO_WritePin(GPIOD, LED_ORANGE_Pin, GPIO_PIN_SET);
        HD44780_Clear();
        HAL_Delay(20);
        HD44780_SetCursor(0,0);
        HD44780_PrintStr("Alerte: Humidite");
        HD44780_SetCursor(0,1);
        HD44780_PrintStr("elevee !");
        HAL_GPIO_WritePin(GPIOD, LED_ORANGE_Pin, GPIO_PIN_RESET);
        HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
      }

      /* if anomaly, blink red LED (non-blocking) */
      if (anomaly_flag)
      {
        anomaly_blink_ts = HAL_GetTick();
        HAL_GPIO_TogglePin(GPIOD, LED_RED_Pin);
      }

      adc_ready = 0; /* consumed */
    }

    /* blink handling for anomaly (runs outside ADC processing) */
    if (anomaly_flag)
    {
      if ((HAL_GetTick() - anomaly_blink_ts) > 500)
      {
        HAL_GPIO_TogglePin(GPIOD, LED_RED_Pin);
        anomaly_blink_ts = HAL_GetTick();
      }
    }

    //state machine block ***************************************************
    switch(mode)
    {
    case DIAGNOSTICS_MODE:
      begin_diagnostics();
      mode = IDLE_MODE;
      idle_pending = 1;
      break;
    case EMERGENCY_MODE:
      begin_emergency();
      mode = IDLE_MODE;
      idle_pending = 1;
      break;
    case IDLE_MODE:
      if(idle_pending)
      {
        idle_output();
        idle_pending = 0;
      }
      break;
    default:
      break;
    }






	  /*************************************************************/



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
  RCC_OscInitStruct.PLL.PLLM = 4;
  RCC_OscInitStruct.PLL.PLLN = 50;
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
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_1) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief ADC2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_ADC2_Init(void)
{

  /* USER CODE BEGIN ADC2_Init 0 */

  /* USER CODE END ADC2_Init 0 */

  ADC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN ADC2_Init 1 */

  /* USER CODE END ADC2_Init 1 */

  /** Configure the global features of the ADC (Clock, Resolution, Data Alignment and number of conversion)
  */
  hadc2.Instance = ADC2;
  hadc2.Init.ClockPrescaler = ADC_CLOCK_SYNC_PCLK_DIV2;
  hadc2.Init.Resolution = ADC_RESOLUTION_12B;
  hadc2.Init.ScanConvMode = ENABLE;
  hadc2.Init.ContinuousConvMode = DISABLE;
  hadc2.Init.DiscontinuousConvMode = DISABLE;
  hadc2.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
  hadc2.Init.ExternalTrigConv = ADC_SOFTWARE_START;
  hadc2.Init.DataAlign = ADC_DATAALIGN_RIGHT;
  hadc2.Init.NbrOfConversion = 4;
  hadc2.Init.DMAContinuousRequests = ENABLE;
  hadc2.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
  if (HAL_ADC_Init(&hadc2) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure for the selected ADC regular channel its corresponding rank in the sequencer and its sample time.
  */
  sConfig.Channel = ADC_CHANNEL_0;
  sConfig.Rank = 1;
  sConfig.SamplingTime = ADC_SAMPLETIME_144CYCLES;
  if (HAL_ADC_ConfigChannel(&hadc2, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure for the selected ADC regular channel its corresponding rank in the sequencer and its sample time.
  */
  sConfig.Channel = ADC_CHANNEL_1;
  sConfig.Rank = 2;
  if (HAL_ADC_ConfigChannel(&hadc2, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure for the selected ADC regular channel its corresponding rank in the sequencer and its sample time.
  */
  sConfig.Channel = ADC_CHANNEL_2;
  sConfig.Rank = 3;
  sConfig.SamplingTime = ADC_SAMPLETIME_480CYCLES;
  if (HAL_ADC_ConfigChannel(&hadc2, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure for the selected ADC regular channel its corresponding rank in the sequencer and its sample time.
  */
  sConfig.Channel = ADC_CHANNEL_3;
  sConfig.Rank = 4;
  if (HAL_ADC_ConfigChannel(&hadc2, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN ADC2_Init 2 */

  /* USER CODE END ADC2_Init 2 */

}

/**
  * @brief I2C1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C1_Init(void)
{

  /* USER CODE BEGIN I2C1_Init 0 */

  /* USER CODE END I2C1_Init 0 */

  /* USER CODE BEGIN I2C1_Init 1 */

  /* USER CODE END I2C1_Init 1 */
  hi2c1.Instance = I2C1;
  hi2c1.Init.ClockSpeed = 100000;
  hi2c1.Init.DutyCycle = I2C_DUTYCYCLE_2;
  hi2c1.Init.OwnAddress1 = 0;
  hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c1.Init.OwnAddress2 = 0;
  hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C1_Init 2 */

  /* USER CODE END I2C1_Init 2 */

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

  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};

  /* USER CODE BEGIN TIM3_Init 1 */

  /* USER CODE END TIM3_Init 1 */
  htim3.Instance = TIM3;
  htim3.Init.Prescaler = 168-1;
  htim3.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim3.Init.Period = 1000-1;
  htim3.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim3.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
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
  sConfigOC.Pulse = 500;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  if (HAL_TIM_PWM_ConfigChannel(&htim3, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM3_Init 2 */

  /* USER CODE END TIM3_Init 2 */
  HAL_TIM_MspPostInit(&htim3);

}

/**
  * @brief TIM6 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM6_Init(void)
{

  /* USER CODE BEGIN TIM6_Init 0 */

  /* USER CODE END TIM6_Init 0 */

  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM6_Init 1 */

  /* USER CODE END TIM6_Init 1 */
  htim6.Instance = TIM6;
  htim6.Init.Prescaler = 5000-1;
  htim6.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim6.Init.Period = 1000-1;
  htim6.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim6) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_UPDATE;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim6, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM6_Init 2 */

  /* USER CODE END TIM6_Init 2 */

}

/**
  * @brief TIM7 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM7_Init(void)
{

  /* USER CODE BEGIN TIM7_Init 0 */

  /* USER CODE END TIM7_Init 0 */

  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM7_Init 1 */

  /* USER CODE END TIM7_Init 1 */
  htim7.Instance = TIM7;
  htim7.Init.Prescaler = 50000-1;
  htim7.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim7.Init.Period = 5000-1;
  htim7.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim7) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim7, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM7_Init 2 */

  /* USER CODE END TIM7_Init 2 */

}

/**
  * Enable DMA controller clock
  */
static void MX_DMA_Init(void)
{

  /* DMA controller clock enable */
  __HAL_RCC_DMA2_CLK_ENABLE();

  /* DMA interrupt init */
  /* DMA2_Stream2_IRQn interrupt configuration */
  HAL_NVIC_SetPriority(DMA2_Stream2_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(DMA2_Stream2_IRQn);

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
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, PUMP_Pin|FAN_Pin|GPIO_PIN_7, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(BUZZER_GPIO_Port, BUZZER_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOD, LED_GREEN_Pin|LED_ORANGE_Pin|LED_RED_Pin|LED_BLUE_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pins : PUMP_Pin FAN_Pin PA7 */
  GPIO_InitStruct.Pin = PUMP_Pin|FAN_Pin|GPIO_PIN_7;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pin : BUZZER_Pin */
  GPIO_InitStruct.Pin = BUZZER_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(BUZZER_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pins : EMERGENCY_BUTTON_Pin DIAGNOSTICS_BUTTON_Pin */
  GPIO_InitStruct.Pin = EMERGENCY_BUTTON_Pin|DIAGNOSTICS_BUTTON_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_RISING;
  GPIO_InitStruct.Pull = GPIO_PULLDOWN;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  /*Configure GPIO pins : LED_GREEN_Pin LED_ORANGE_Pin LED_RED_Pin LED_BLUE_Pin */
  GPIO_InitStruct.Pin = LED_GREEN_Pin|LED_ORANGE_Pin|LED_RED_Pin|LED_BLUE_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOD, &GPIO_InitStruct);

  /* EXTI interrupt init*/
  HAL_NVIC_SetPriority(EXTI15_10_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(EXTI15_10_IRQn);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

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
#ifdef USE_FULL_ASSERT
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

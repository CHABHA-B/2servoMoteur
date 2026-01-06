/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Servo control TIM1 CH1 & CH2 (-90° to +90°)
  ******************************************************************************
  */
/* USER CODE END Header */

#include "main.h"
#include "tim.h"
#include "gpio.h"

/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* USER CODE BEGIN Defines */
#define SERVO_MIN     1000   // -90°
#define SERVO_MAX     2000   // +90°
#define SERVO_CENTER  1500   // 0°
/* USER CODE END Defines */

/* USER CODE BEGIN Prototypes */
void Servo_SetAngle(uint32_t channel, int8_t angle);
void Servo_MoveSmooth(uint32_t channel, int8_t start, int8_t end, uint16_t delay_ms);
/* USER CODE END Prototypes */

int main(void)
{
  HAL_Init();
  SystemClock_Config();

  MX_GPIO_Init();
  MX_TIM1_Init();

  /* === Start PWM on TIM1 CH1 & CH2 === */
  HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1);
  HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_2);
  __HAL_TIM_MOE_ENABLE(&htim1);
  /* Position neutre */
  Servo_SetAngle(TIM_CHANNEL_1, 0);
  Servo_SetAngle(TIM_CHANNEL_2, 0);

  while (1)
  {
    Servo_MoveSmooth(TIM_CHANNEL_1, -90,  90, 10);
    Servo_MoveSmooth(TIM_CHANNEL_2,  90, -90, 10);
    HAL_Delay(500);

    Servo_MoveSmooth(TIM_CHANNEL_1,  90, -90, 10);
    Servo_MoveSmooth(TIM_CHANNEL_2, -90,  90, 10);
    HAL_Delay(500);
  }
}

/* ================= SERVO FUNCTIONS ================= */

void Servo_SetAngle(uint32_t channel, int8_t angle)
{
    uint32_t pulse;

    if (angle < -90) angle = -90;
    if (angle >  90) angle =  90;

    /* Mapping -90..+90 → 1000..2000 */
    pulse = SERVO_CENTER + (angle * (SERVO_MAX - SERVO_MIN)) / 180;

    __HAL_TIM_SET_COMPARE(&htim1, channel, pulse);
}

void Servo_MoveSmooth(uint32_t channel, int8_t start, int8_t end, uint16_t delay_ms)
{
    if (start < end)
    {
        for (int8_t a = start; a <= end; a++)
        {
            Servo_SetAngle(channel, a);
            HAL_Delay(delay_ms);
        }
    }
    else
    {
        for (int8_t a = start; a >= end; a--)
        {
            Servo_SetAngle(channel, a);
            HAL_Delay(delay_ms);
        }
    }
}

/* ================= SYSTEM CLOCK ================= */

void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE0);

  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_MSI;
  RCC_OscInitStruct.MSIState = RCC_MSI_ON;
  RCC_OscInitStruct.MSIClockRange = RCC_MSIRANGE_6;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_MSI;
  RCC_OscInitStruct.PLL.PLLM = 1;
  RCC_OscInitStruct.PLL.PLLN = 55;
  RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;
  HAL_RCC_OscConfig(&RCC_OscInitStruct);

  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK
                             | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_5);
}

void Error_Handler(void)
{
  __disable_irq();
  while (1) {}
}

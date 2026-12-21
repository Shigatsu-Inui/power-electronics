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
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "led.h"
#include "key.h"
#include "adc.h"
#include "oled.h"
#include "pwm.h"
#include "DAC.h"
#include "dma.h"
#include "USART.h"
#include "measure.h"
#include "pid_yyds.h"
#include "my_pr.h"
#include "notchfilter.h"
//#include "stdio.h"

#define rV_max 500//V
#define rV_min 2//V
#define add_step 0.1
#define sqr2 1.414f//�������2
#define COLS 3 //adcͨ��
#define TNUM 1//һ��ͨ��1������

uint8_t Keynum;//����
float adcdiff;
// ccrA removed
// M removed
float adv=0;
uint16_t cnt=0;
volatile float Vin, Iin, Vdc;
// Sine_ref removed

// PFC双环参数
// 电压外环PI: Im = PIv(Vref - notch_out)
float targe_V = 40.0f;
float Kpv = 0.1f;
float Kiv = 8.0f;
float v_upper = 20.0f;
float v_lower = -20.0f;

// 电流内环PI: u = PIc(Iref - |Iin|)
float Kpc = 300.0f;
float Kic = 0.0f;
float c_upper = 4249.0f;
float c_lower = 0.0f;

volatile float Picontrol_out;       // 电压外环输出Im
volatile float Picontrol_out_inner; // 电流内环输出u

// 陷波器参数 (滤除100Hz纹波)
float Q = 50.0f;
float Wc = 6.28f * 100.0f;
float Ts = 0.00005f;
volatile float notch_out;
NotchFilter notch_control;

Pi voltage_loop;// 电压外环
Pi current_loop;// 电流内环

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
//  MX_TIM3_Init();
  MX_TIM1_Init();
  MX_DMA_Init();
  MX_ADC1_Init();
  MX_DAC1_Init();
//  MX_UART5_Init();
  
  /* USER CODE BEGIN 2 */
    OLED_Init();
    Key_Init();
    
    
    
    PI_clc(&current_loop);
    PI_Init(&current_loop, Kpc, Kic, c_upper, c_lower);

    PI_clc(&voltage_loop);
    PI_Init(&voltage_loop, Kpv, Kiv, v_upper, v_lower);

    NotchFilter_Init(&notch_control,Q,Wc,Ts);
    
    
    HAL_ADCEx_Calibration_Start(&hadc1,ADC_SINGLE_ENDED);
    HAL_ADC_Start_DMA(&hadc1,(uint32_t*)AD_Value,COLS*TNUM);
    HAL_TIM_PWM_Start(&htim1,TIM_CHANNEL_1);
    HAL_TIMEx_PWMN_Start(&htim1,TIM_CHANNEL_1);
    HAL_TIM_PWM_Start(&htim1,TIM_CHANNEL_2);
    HAL_TIMEx_PWMN_Start(&htim1,TIM_CHANNEL_2);
    HAL_DAC_Start(&hdac1,DAC1_CHANNEL_2);
    HAL_TIM_Base_Start_IT(&htim1);
	OLED_ShowString(0,0,"Vin:",OLED_8X16);
	OLED_ShowString(0,16,"Iin:",OLED_8X16);
    OLED_ShowString(0,32,"Vdc:",OLED_8X16);
    OLED_ShowString(0,48,"u  :",OLED_8X16);
    OLED_ShowChar(80,0,'V',OLED_8X16);
    OLED_ShowChar(80,32,'V',OLED_8X16);
    OLED_ShowChar(80,16,'A',OLED_8X16);
    OLED_Update();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
          Keynum=Key_GetNum();
            
   //    if(Keynum==1)
//    {
//    targe_V+=add_step;
//    
//        if(targe_V>rV_max)
//        targe_V=rV_max;
//        
//    }
//    if(Keynum==2)
//    {
//    targe_V-=add_step;
//    
//        if(targe_V<rV_min)
//        targe_V=rV_min;
//    }
 

        HAL_Delay(100);
        OLED_ShowFloatNum(32, 0,AC_rms.AC_Vin_rms,2,2,OLED_8X16);
		    OLED_ShowFloatNum(32, 16,AC_rms.AC_Iin_rms,2,2,OLED_8X16);
        OLED_ShowFloatNum(32, 32,AC_rms.DC_Vout_rms,2,2,OLED_8X16);
        OLED_ShowFloatNum(32, 48, Picontrol_out_inner,3,2,OLED_8X16);
		    OLED_Update();
          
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
  HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1_BOOST);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = RCC_PLLM_DIV4;
  RCC_OscInitStruct.PLL.PLLN = 85;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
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

/* USER CODE BEGIN 4 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{   

    if(htim->Instance==TIM1)
    {
        Key_Tick();//����ɨ��

          calculate_rms();//������Чֵ

/**************************************/
//����spwm��


//����
    
        
//        adv=(adcdiff-2048.0f)/4095.0f*3.3f*25.0f/32.0f;
//        TIM1->CCR1=(uint32_t)(4250.0f+adv*4250.0f);

        
        
/**************************************/

        Vin=get_AC_Vin();//电压瞬时值
        Iin=get_AC_Iin();//电流瞬时值
        Vdc=get_DC_Vout();//直流电压

        // Compute |Vin|
        float abs_Vin = (Vin > 0.0f ? Vin : -Vin);

        if(Vdc < 25.0f) {
            // Undervoltage: stop loop, clear PI integrators
            PI_clc(&voltage_loop);
            PI_Init(&voltage_loop, Kpv, Kiv, v_upper, v_lower);
            PI_clc(&current_loop);
            PI_Init(&current_loop, Kpc, Kic, c_upper, c_lower);
            Picontrol_out = 0.0f;
            Picontrol_out_inner = 0.0f;
            TIM1->CCR1 = 0;
            TIM1->CCR2 = 0;
        } else if(Vdc > 36.0f) {
            // Normal operation: start loop
            // Apply notch filter to Vdc (remove 100Hz ripple)
            NotchFilter_Next(&notch_control, Vdc);
            notch_out = NotchFilter_GetOutput(&notch_control);

            // 1. Voltage outer loop: Im = PIv(Vref - notch_out)
            Picontrol_out = IncPIDCal(&voltage_loop, notch_out, targe_V);
            if(Picontrol_out < 0.0f) Picontrol_out = 0.0f;

            // 2. Current reference: Iref = Im * |Vin| / (26.5 * sqrt(2))
            float Iref = Picontrol_out * abs_Vin / (26.5f * sqr2);

            // 3. Current inner loop: u = PIc(Iref - |Iin|)
            float abs_Iin = (Iin > 0.0f ? Iin : -Iin);
            Picontrol_out_inner = IncPIDCal(&current_loop, abs_Iin, Iref);

            // 4. PWM: Gate = (u > Triangle) -> u maps to timer counts
            uint32_t ccr_val = (uint32_t)Picontrol_out_inner;
            if(ccr_val > 4249) ccr_val = 4249;
            TIM1->CCR1 = ccr_val;
            TIM1->CCR2 = ccr_val;
        } else {
            // Transition zone (25V~37V): hold, no calculation
            TIM1->CCR1 = 0;
            TIM1->CCR2 = 0;
        }

    }
}
//int fputc(int ch,FILE*stream)//���ڵ���
//{
//    HAL_UART_Transmit(&huart5,(uint8_t*)&ch,1,10);
//    return ch;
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

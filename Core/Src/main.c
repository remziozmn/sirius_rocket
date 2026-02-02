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

// roketin durumları
typedef enum
{
  DURUM_YERDE_BEKLEME = 0, // roket yerde bekliyor
  DURUM_YUKSELME,
  DURUM_APOGEE,                 // zirve noktasına yaklaşıyor
  DURUM_BIRINCI_PARASUT_ACILDI, // birinci paraşüt açıldı
  DURUM_IKINCI_PARASUT_ACILDI,  // ikinci paraşüt açıldı 600m altı
  DURUM_INIS_TAMAMLANDI,        // iniş tamamlandı
} RoketDurumu;

RoketDurumu anlik_durum = DURUM_YERDE_BEKLEME; // başlangıc durumu

// sensor verileri
float anlik_basinc = 0.0;   // Pa
float anlik_sicaklik = 0.0; // C
float anlik_irtifa = 0.0;   // m
float onceki_irtifa = 0.0;  // m
float dikey_hiz = 0.0;      // m/s

// hesaplama
float hava_yogunlugu = 0.0; // kg/m^3
float Max_Irtifa = 0.0;     // m

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

float hava_yogunlugu_hesapla(float basinc, float sicaklik_C)
{

  float R = 287.05;                            // R:gaz sabiti (287.05 J/(kg·K)
  float sicaklik_kelvin = sicaklik_C + 273.15; // Celsius'tan Kelvin'e dönüşüm

  if (sicaklik_kelvin == 0)
  { // sıcaklık 0 olması durumu
    return 0.0;
  }

  float yogunluk = basinc / (R * sicaklik_kelvin);
  return yogunluk;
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
  /* USER CODE BEGIN 2 */

  /* USER CODE END 2 */

  /* Infinite loop */
  while (1)
  {
    /* USER CODE BEGIN WHILE */

    //  sensör verilerini oku
    // (İleride buraya gerçek sensör okuma fonksiyonlarını yazılacak)
    // anlik_irtifa = BMP280_Oku_Irtifa();
    // anlik_basinc = BMP280_Oku_Basinc();

    // dikey hızı hesapla
    dikey_hiz = anlik_irtifa - onceki_irtifa;

    hava_yogunlugu = hava_yogunlugu_hesapla(anlik_basinc, anlik_sicaklik);

    // state machine
    switch (anlik_durum)
    {
    case DURUM_YERDE_BEKLEME:
      if (anlik_irtifa > 10.0) // roket kalkış yaptıysa
      {
        anlik_durum = DURUM_YUKSELME;
      }
      break;

    case DURUM_YUKSELME:
      if (dikey_hiz < -1.5) // roket 0 ın altına inmeye başladıysa
      {
        // bazı işlemler
        anlik_durum = DURUM_BIRINCI_PARASUT_ACILDI;
      }
      break;

    case DURUM_BIRINCI_PARASUT_ACILDI:
      if (anlik_irtifa < 600.0) // roket 600m altına düştüyse
      {
        // ikinci paraşüt açma işlemleri

        anlik_durum = DURUM_IKINCI_PARASUT_ACILDI;
      }
      break;

    case DURUM_IKINCI_PARASUT_ACILDI:
      if (anlik_irtifa < 10.0 && dikey_hiz > -0.5 && dikey_hiz < 0.5) // roket yere indi
      {
        anlik_durum = DURUM_INIS_TAMAMLANDI;
      }
    case DURUM_INIS_TAMAMLANDI:
      // iniş tamamlandıktan sonra yapılacak işlemler
      break;

    default:
      break;
    }

    // güncelleme
    onceki_irtifa = anlik_irtifa;
    HAL_Delay(100);

    /* USER CODE END WHILE */
  }
  /* USER CODE BEGIN 3 */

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
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
   */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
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

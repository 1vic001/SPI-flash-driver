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
#include <stdint.h>
#include <stdbool.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define PAGE_SIZE 256
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
UART_HandleTypeDef huart2;

/* USER CODE BEGIN PV */
volatile bool rx_not_empty = true;
volatile bool tx_empty = false;
uint32_t system_ticks;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART2_UART_Init(void);
uint8_t spi_transfer(uint8_t data);
void flash_jedec_id(uint8_t *jedec_id);
void flash_write_enable();
void flash_read(uint32_t address, uint8_t *buffer, uint32_t length);
void flash_write(uint32_t address, uint8_t *buffer, uint32_t length);
void flash_sector_erase(uint32_t address);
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
  MX_USART2_UART_Init();
  /* USER CODE BEGIN 2 */


  // PA5 - SCK | PA6 - MISO | PA7 - MOSI | PA4 - CS

  RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
  RCC->APB2ENR |= RCC_APB2ENR_SPI1EN;

  GPIOA->MODER &= ~(GPIO_MODER_MODER4_Msk | GPIO_MODER_MODER5_Msk
		  | GPIO_MODER_MODER6_Msk | GPIO_MODER_MODER7_Msk);

  GPIOA->MODER |= ((0b01 << GPIO_MODER_MODER4_Pos) | (0b10 << GPIO_MODER_MODER5_Pos)
		  | (0b10 << GPIO_MODER_MODER6_Pos) | (0b10 << GPIO_MODER_MODER7_Pos));

  GPIOA->AFR[0] &= ~(GPIO_AFRL_AFSEL5_Msk | GPIO_AFRL_AFSEL6_Msk |
                     GPIO_AFRL_AFSEL7_Msk);

  GPIOA->AFR[0] |= ((0b0101 << GPIO_AFRL_AFSEL5_Pos) | (0b0101 << GPIO_AFRL_AFSEL6_Pos)
		  | (0b0101 << GPIO_AFRL_AFSEL7_Pos));

  GPIOA->OSPEEDR &= ~(
      GPIO_OSPEEDR_OSPEED5_Msk |
      GPIO_OSPEEDR_OSPEED6_Msk |
      GPIO_OSPEEDR_OSPEED7_Msk
  );

  GPIOA->OSPEEDR |= (
      (0b10 << GPIO_OSPEEDR_OSPEED5_Pos) |
      (0b10 << GPIO_OSPEEDR_OSPEED6_Pos) |
      (0b10 << GPIO_OSPEEDR_OSPEED7_Pos)
  );

  GPIOA->BSRR = GPIO_BSRR_BS4;

  SPI1->CR1 &= ~SPI_CR1_BR_Msk;
  SPI1->CR1 |= (0b111 << SPI_CR1_BR_Pos);

  SPI1->CR1 |= SPI_CR1_MSTR; // master select

  SPI1->CR1 &= ~SPI_CR1_CPOL; // clock polarity -> 0 | CLOCK idle state -> LOW

  SPI1->CR1 &= ~SPI_CR1_CPHA; // clock phase -> 0 | first clock transition is the first data capture edge

  SPI1->CR1 |= SPI_CR1_SSM; // software management for slave

  SPI1->CR1 |= SPI_CR1_SSI; // NSS pin -> active HIGH

  //SPI1->CR2 |= SPI_CR2_TXEIE;
  //SPI1->CR2 |= SPI_CR2_RXNEIE;

  SPI1->CR1 |= SPI_CR1_SPE;

  flash_sector_erase(0x00);

  uint8_t buffer[32];
  for (int i = 0; i < 32; i++) {
	  buffer[i] = 0xE7;
  }

  flash_write(0xF0, buffer, sizeof(buffer));

  uint8_t receive_buffer[32];

  flash_read(0xF0, receive_buffer, sizeof(receive_buffer));






  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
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
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 16;
  RCC_OscInitStruct.PLL.PLLN = 336;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV4;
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
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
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

  /* USER CODE BEGIN USART2_Init 0 */

  /* USER CODE END USART2_Init 0 */

  /* USER CODE BEGIN USART2_Init 1 */

  /* USER CODE END USART2_Init 1 */
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 115200;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART2_Init 2 */

  /* USER CODE END USART2_Init 2 */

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
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin : B1_Pin */
  GPIO_InitStruct.Pin = B1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(B1_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : LD2_Pin */
  GPIO_InitStruct.Pin = LD2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(LD2_GPIO_Port, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

uint8_t spi_transfer(uint8_t data) {
	while(!(SPI1->SR & SPI_SR_TXE));

	SPI1->DR = data;

	while(!(SPI1->SR & SPI_SR_RXNE));

	uint8_t received = SPI1->DR;

	return received;

}

void CS_LOW() {
	GPIOA->BSRR = GPIO_BSRR_BR4;
}

void CS_HIGH() {
	GPIOA->BSRR = GPIO_BSRR_BS4;
}

uint8_t flash_read_status1() {
	uint8_t status;

	CS_LOW();

	spi_transfer(0x05);

	status = spi_transfer(0xFF);

	while (SPI1->SR & SPI_SR_BSY);

	CS_HIGH();

	return status;
}

void flash_jedec_id(uint8_t *jedec_id) {

	CS_LOW();

	spi_transfer(0x9F);
    jedec_id[0] = spi_transfer(0xFF);
    jedec_id[1] = spi_transfer(0xFF);
	jedec_id[2] = spi_transfer(0xFF);

	while (SPI1->SR & SPI_SR_BSY); // wait while transaction is not finished

	CS_HIGH();
}

void flash_write_enable() {
	CS_LOW();

	spi_transfer(0x06);

	while (SPI1->SR & SPI_SR_BSY);

	CS_HIGH();
}

void spi_send_address(uint32_t address) {
	// spi_transfer() transmits only 8 bits,
	//so you need to shift the result so it doesn't get truncated
	spi_transfer((uint8_t)(address >> 16));
	spi_transfer((uint8_t)(address >> 8));
	spi_transfer((uint8_t)(address));
}

void flash_read(uint32_t address, uint8_t *buffer, uint32_t length) {

	CS_LOW();

	spi_transfer(0x03);

	spi_send_address(address);

	for (uint32_t i = 0; i < length; i++) {
		buffer[i] = spi_transfer(0xFF);
	}

	while (SPI1->SR & SPI_SR_BSY);


	CS_HIGH();

}

uint32_t flash_page_program(uint32_t address, uint8_t *buffer, uint32_t length) {

	uint32_t available_length = (PAGE_SIZE - (address % PAGE_SIZE));

	uint32_t bytes_to_write = (available_length < length) ? available_length : length;

	flash_write_enable();

	CS_LOW();

	spi_transfer(0x02);

	spi_send_address(address);

	for (uint32_t i = 0; i < bytes_to_write; i++) {
		spi_transfer(buffer[i]);
	}

	while (SPI1->SR & SPI_SR_BSY); // STM32 busy check

	CS_HIGH();

	while (flash_read_status1() & 0x01); // flash busy check (read data sheet)


	return bytes_to_write;

}

void flash_write(uint32_t address, uint8_t *buffer, uint32_t length) {
	uint32_t position = 0;

	while (position < length) {
		position += flash_page_program(address+position, &buffer[position], length-position);
	}
}

void flash_sector_erase(uint32_t address) {
	flash_write_enable();

	CS_LOW();

	spi_transfer(0x20);

	spi_send_address(address);

	while(SPI1->SR & SPI_SR_BSY);

	CS_HIGH();

	while(flash_read_status1() & 0x01);

}

void SPI1_IRQHandler() {
	if (SPI1->SR & SPI_SR_TXE) {
		tx_empty = true;
	}

	if (SPI1->SR & SPI_SR_RXNE) {
		rx_not_empty = true;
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

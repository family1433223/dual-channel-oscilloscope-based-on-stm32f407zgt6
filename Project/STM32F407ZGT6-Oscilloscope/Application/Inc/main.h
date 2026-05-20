#ifndef __MAIN_H
#define __MAIN_H

#include "stm32f4xx_hal.h"

#define ADC_BUF_SIZE             512U
#define ADC_DMA_BUF_SIZE         (ADC_BUF_SIZE * 2U)
#define ADC_MAX_INPUT_VOLTAGE    12.0f
#define ADC_REFERENCE_VOLTAGE    3.3f
#define ADC_FULL_SCALE           4095.0f

#define CHANNEL_1_PIN            GPIO_PIN_0
#define CHANNEL_1_PORT           GPIOA
#define CHANNEL_2_PIN            GPIO_PIN_1
#define CHANNEL_2_PORT           GPIOA

#define LCD_WIDTH                240U
#define LCD_HEIGHT               320U
#define GRID_COLOR               0x18E3U
#define CH1_COLOR                0x07E0U
#define CH2_COLOR                0xF800U

extern ADC_HandleTypeDef hadc1;
extern DMA_HandleTypeDef hdma_adc1;
extern SPI_HandleTypeDef hspi2;

extern uint16_t adc_dma_buffer[ADC_DMA_BUF_SIZE];
extern uint16_t adc_buffer_ch1[ADC_BUF_SIZE];
extern uint16_t adc_buffer_ch2[ADC_BUF_SIZE];
extern volatile uint8_t adc_frame_ready;

void SystemClock_Config(void);
void Error_Handler(void);

#endif

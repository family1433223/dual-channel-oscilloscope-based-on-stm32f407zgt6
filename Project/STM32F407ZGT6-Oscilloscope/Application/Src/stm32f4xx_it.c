#include "main.h"
#include "stm32f4xx_it.h"

void DMA2_Stream0_IRQHandler(void)
{
    HAL_DMA_IRQHandler(&hdma_adc1);
}

void SysTick_Handler(void)
{
    HAL_IncTick();
}

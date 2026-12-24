#include "delay_us.h"
#include <stm32f3xx_hal.h>

void delay_us(uint16_t delay)
{
	uint16_t start = TIM6->CNT;
	uint16_t now = start;

	while ((uint16_t)(now-start) < delay) {
		now = TIM6->CNT;
	}
}

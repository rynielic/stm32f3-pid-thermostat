#include "ds18b20.h"
#include <stdbool.h>
#include <stm32f3xx_hal.h>
#include "main.h"
#include "delay_us.h"
#include "ds18b20_parse.h"

// Reading the OneWire line`s state
static bool read_line(GPIO_TypeDef* gpio, uint16_t pin)
{
	return HAL_GPIO_ReadPin(gpio, pin) == GPIO_PIN_SET;
}

// Onewire Bus init. Returns DS18B20_OK if the sensor was found
static ds18b20_status_t ow_reset(void)
{
	HAL_GPIO_WritePin(GPIOC, DS18B20_Pin, GPIO_PIN_SET); // Should be HIGH
	delay_us(10); // pull-up
	if (!read_line(GPIOC, DS18B20_Pin)) return DS18B20_ERR_BUS_STUCK_LOW;

	HAL_GPIO_WritePin(GPIOC, DS18B20_Pin, GPIO_PIN_RESET); // |
	delay_us(480);										   // |> Master reset pulse
	HAL_GPIO_WritePin(GPIOC, DS18B20_Pin, GPIO_PIN_SET);   // |

	delay_us(70); // DS18B20 should wait and respond by 240 presence pulse

	bool present = !read_line(GPIOC, DS18B20_Pin); // LOW = sensor found
	if (!present) return DS18B20_ERR_NO_PRESENCE;

	delay_us(410); // DS18B20 releases, the line should be HIGH
	if (!read_line(GPIOC, DS18B20_Pin)) return DS18B20_ERR_BUS_STUCK_LOW;

	return DS18B20_OK;
}

// Write one bit
static void ow_write_bit(bool bit)
{
	HAL_GPIO_WritePin(GPIOC, DS18B20_Pin, GPIO_PIN_RESET);
	if (bit) {
		delay_us(5);
		HAL_GPIO_WritePin(GPIOC, DS18B20_Pin, GPIO_PIN_SET);
		delay_us(55);
	}
	else {
		delay_us(60);
		HAL_GPIO_WritePin(GPIOC, DS18B20_Pin, GPIO_PIN_SET);
		delay_us(5);
	}
}
// Read one bit
static bool ow_read_bit(void)
{
    HAL_GPIO_WritePin(GPIOC, DS18B20_Pin, GPIO_PIN_RESET);
    delay_us(3);

    HAL_GPIO_WritePin(GPIOC, DS18B20_Pin, GPIO_PIN_SET);
    delay_us(10);

    bool bit = read_line(GPIOC, DS18B20_Pin);

    delay_us(47);
    return bit;
}

// Write one byte
static void ow_write_byte(uint8_t byte)
{
	for (int i=0; i<8; i++) {
		ow_write_bit(((byte >> i) & 1U) == 1);
	}
}

// Read one byte
static uint8_t ow_read_byte(void)
{
	uint8_t byte = 0;
	for (int i = 0; i<8; i++){
		if (ow_read_bit()) {
			byte |= (uint8_t)(1U << i);
		}
	}
	return byte;
}

// Read scratchpad on the sensor
ds18b20_status_t ds18b20_read_scratchpad(uint8_t scratchpad[9], int32_t *out_centi_c)
{
	if (scratchpad == NULL || out_centi_c == NULL) return DS18B20_ERR_NULL;

	ds18b20_status_t reset_status = ow_reset();
	if (reset_status != DS18B20_OK) return reset_status;

	ow_write_byte(0xCC); // skip ROM
	ow_write_byte(0xBE); // read scratchpad

	for (int i = 0; i < 9; i++) {
		scratchpad[i] = ow_read_byte();
	}

	return ds18b20_parse(scratchpad, 9, out_centi_c);
}

// Measure the temperature
ds18b20_status_t ds18b20_read_temperature(int32_t *out_centi_c)
{
	if (out_centi_c == NULL) return DS18B20_ERR_NULL;

	ds18b20_status_t reset_status = ow_reset();
	if (reset_status != DS18B20_OK) return reset_status;

	ow_write_byte(0xCC); // skip ROM
	ow_write_byte(0x44); // Convert T
	HAL_Delay(750);

	uint8_t scratchpad[9];
	int32_t centi_c;
	for (int attempt = 0; attempt < 3; attempt ++) {
		ds18b20_status_t scratchpad_status = ds18b20_read_scratchpad(scratchpad, &centi_c);
		if (scratchpad_status == DS18B20_OK) {
			*out_centi_c = centi_c;
			return DS18B20_OK;
		}
		else if (scratchpad_status == DS18B20_ERR_CRC) {
			continue;
		}
		else {
			return scratchpad_status;
		}
	}


	return DS18B20_ERR_CRC;
}

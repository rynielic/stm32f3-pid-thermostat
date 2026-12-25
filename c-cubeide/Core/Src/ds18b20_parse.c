#include "ds18b20_parse.h"
#include <stdint.h>
#include <stddef.h>
#include "crc8.h"

ds18b20_status_t ds18b20_parse(const uint8_t *buf, size_t len, int32_t *out_centi_c)
{
	if (buf == NULL || out_centi_c == NULL) {
		return DS18B20_ERR_NULL;
	}
	if (len != 9U) {
		return DS18B20_ERR_BAD_SCRATCHPAD;
	}

	uint8_t or_all = 0x00U;
	uint8_t and_all = 0xFFU;
	for (size_t i = 0U; i < len; i++) {
		or_all |= buf[i];
		and_all &= buf[i];
	}

	if (or_all == 0x00U) {
		return DS18B20_ERR_BUS_STUCK_LOW;
	}
	if (and_all == 0xFFU) {
		return DS18B20_ERR_BUS_OPEN;
	}
	if (crc8(buf, 8) != buf[8]){
		return DS18B20_ERR_CRC;
	}
	if (((buf[4] & 0x9FU) != 0x1FU) || (buf[5] != 0xFFU) || (buf[7] != 0x10U)) {
		return DS18B20_ERR_BAD_SCRATCHPAD;
	}

	int16_t raw = (int16_t)(((uint16_t)buf[1] << 8) | (uint16_t)buf[0]);
	int32_t centi_c = ((int32_t)raw *100) / 16;
	if (centi_c > 12500 || centi_c < -5500) {
		return DS18B20_ERR_TEMP_OUTSIDE_RANGE;
	}

	*out_centi_c = centi_c;
	return DS18B20_OK;
}


float ds18b20_centi_to_c(int32_t centi_c)
{
	return ((float)centi_c / 100.0f);
}

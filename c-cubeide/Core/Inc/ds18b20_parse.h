#ifndef DS18B20_PARSE_H
#define DS18B20_PARSE_H

#include <stddef.h>
#include <stdint.h>

typedef enum {
	DS18B20_OK = 0,
	DS18B20_ERR_NULL,
	DS18B20_ERR_BUS_STUCK_LOW,
	DS18B20_ERR_NO_PRESENCE,
	DS18B20_ERR_CRC,
	DS18B20_ERR_BAD_SCRATCHPAD,
	DS18B20_ERR_BUS_OPEN,
	DS18B20_ERR_TEMP_OUTSIDE_RANGE,
} ds18b20_status_t;

ds18b20_status_t ds18b20_parse(const uint8_t *buf, size_t len, int32_t *out_centi_c);
float ds18b20_centi_to_c(int32_t centi_c);

#endif

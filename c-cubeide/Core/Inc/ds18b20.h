#ifndef DS18B20_H
#define DS18B20_H

#include <stdint.h>
#include "ds18b20_parse.h"

ds18b20_status_t ds18b20_read_scratchpad(uint8_t scratchpad[9], int32_t *out_centi_c);
ds18b20_status_t ds18b20_read_temperature(int32_t *out_centi_c);

#endif

#ifndef SD_LOGGER_H
#define SD_LOGGER_H
#include <stdint.h>

void sd_init(void);
void sd_log_data(uint16_t adc_raw, float alcoolemie_mgL);

#endif
#ifndef NMEA_H
#define NMEA_H
#include <stdint.h>

int nmea_is_valid_start(const char *sentece);
int nmea_compute_checksum(const char *sentence, uint8_t *out_checksum);


#endif
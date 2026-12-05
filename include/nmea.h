#ifndef NMEA_H
#define NMEA_H
#include <stddef.h>
#include <stdint.h>

int nmea_is_valid_start(const char *sentece);
int nmea_compute_checksum(const char *sentence, uint8_t *out_checksum);

int nmea_verify_checksum(const char *sentence);
int nmea_get_field(const char *sentence, int field_index, char *out,
                   size_t out_size);
int nmea_parse_coord(const char *coord_str, char hemi, double *out_deg);

#endif

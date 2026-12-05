#include "nmea.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>

int main(void) {

  assert(nmea_is_valid_start("$GPRMC,123519") == 1);
  assert(nmea_is_valid_start("GPRMC,123519") == 0);
  assert(nmea_is_valid_start("") == 0);
  assert(nmea_is_valid_start(NULL) == 0);

  uint8_t cs = 0;
  assert(nmea_compute_checksum("$A*41", &cs) == 0);
  assert(cs == 0x41);

  assert(nmea_compute_checksum("$GPRMC,123519*6A", &cs) == 0);
  assert(cs == 0x6A);

  assert(nmea_compute_checksum("$GPRMC,123519", &cs) == -1);
  assert(nmea_compute_checksum(NULL, &cs) == -1);
  assert(nmea_compute_checksum("$A*41", NULL) == -1);

  assert(nmea_verify_checksum("$A*41") == 1);
  assert(nmea_verify_checksum("$GPRMC,123519*6A") == 1);
  assert(nmea_verify_checksum("$GPRMC,123519*6a") == 1);

  assert(nmea_verify_checksum("$GPRMC,123519*6B") == 0);
  assert(nmea_verify_checksum("$A*4") == 0);
  assert(nmea_verify_checksum("$A*") == 0);
  assert(nmea_verify_checksum("$A*4G") == 0);
  assert(nmea_verify_checksum("$GPRMC,123519") == 0);
  assert(nmea_verify_checksum(NULL) == 0);

  printf("All NMEA tests passed!\n");

  return 0;
}

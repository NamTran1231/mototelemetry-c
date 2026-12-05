#include "nmea.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>


int nmea_is_valid_start(const char *sentence) {
  if (sentence != NULL && sentence[0] == '$') {
    return 1;
  }
  return 0;
}

int nmea_compute_checksum(const char *sentence, uint8_t *out_checksum) {
  if (sentence == NULL || out_checksum == NULL || sentence[0] != '$') {
    return -1;
  }

  uint8_t sum = 0;
  size_t i = 1;
  while (sentence[i] != '\0' && sentence[i] != '*') {
    sum ^= (uint8_t)sentence[i];
    i++;
  }

  if (sentence[i] != '*') {
    return -1;
  }

  *out_checksum = sum;
  return 0;
}

static int hex_char_to_val(char c) {
  if (c >= '0' && c <= '9') {
    return c - '0';
  }
  if (c >= 'A' && c <= 'F') {
    return c - 'A' + 10;
  }
  if (c >= 'a' && c <= 'f') {
    return c - 'a' + 10;
  }

  return -1;
}

int nmea_verify_checksum(const char *sentence) {
  uint8_t computed = 0;
  if (nmea_compute_checksum(sentence, &computed) != 0) {
    return 0;
  }

  const char *star = strchr(sentence, '*');
  if (star[1] == '\0' || star[2] == '\0') {
    return 0;
  }

  int hi = hex_char_to_val(star[1]);
  int low = hex_char_to_val(star[2]);
  if (hi < 0 || low < 0) {
    return 0;
  }

  uint8_t result = (uint8_t)((hi << 4) | low);

  return (computed == result);
}

int nmea_get_field(const char *sentence, int field_index, char *out,
                   size_t out_size) {
    if (sentence == NULL || out == NULL || field_index < 0 || out_size == 0) {
      return -1;
    }
    
    int current_field = 0;
    size_t i = 0; 
    while(current_field < field_index){
      if(sentence[i] == '\0' || sentence[i] == '*'){
        return -1;
      }else if(sentence[i] == ',') {
        current_field++;
      }
      i++;
    }

    size_t len = 0;
    while(sentence[i] != '\0' && sentence[i] != ',' && sentence[i] != '*'){
      if(len + 1 >= out_size) return -1;
      out[len] = sentence[i];
      len++;
      i++;
    }
  out[len] = '\0';
  return 0;
}  

int nmea_parse_coord(const char *coord_str, char hemi, double *out_deg){
  if(coord_str == NULL || coord_str[0] == '\0' || out_deg == NULL){
    return -1;
  }

  char *endptr = NULL;
  double raw = strtod(coord_str, &endptr);
  if (endptr == coord_str || *endptr != '\0' || !isfinite(raw) || raw < 0.0) {
      return -1;
  }

  int degrees = (int)(raw / 100.0);
  double minutes = raw - (degrees * 100.0);
  if (minutes >= 60.0) {
      return -1;
  }
  double decimal = degrees + (minutes / 60.0);
  if (hemi == 'N' || hemi == 'S') {
      if (decimal > 90.0) return -1;
      if (hemi == 'S') decimal = -decimal;
  } else if (hemi == 'E' || hemi == 'W') {
      if (decimal > 180.0) return -1;
      if (hemi == 'W') decimal = -decimal;
  } else {
      return -1;
  }
  *out_deg = decimal;
  return 0;
}

#include "nmea.h"
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

static void test_valid_start(void) {
    assert(nmea_is_valid_start("$GPRMC,123519") == 1);
    assert(nmea_is_valid_start("GPRMC,123519") == 0);
    assert(nmea_is_valid_start("") == 0);
    assert(nmea_is_valid_start(NULL) == 0);
}

static void test_compute_checksum(void) {
    uint8_t cs = 0;
    assert(nmea_compute_checksum("$A*41", &cs) == 0);
    assert(cs == 0x41);

    assert(nmea_compute_checksum("$GPRMC,123519*6A", &cs) == 0);
    assert(cs == 0x6A);

    assert(nmea_compute_checksum("$GPRMC,123519", &cs) == -1);
    assert(nmea_compute_checksum(NULL, &cs) == -1);
    assert(nmea_compute_checksum("$A*41", NULL) == -1);
}

static void test_verify_checksum(void) {
    assert(nmea_verify_checksum("$GPRMC,123519*6A") == 1);
    assert(nmea_verify_checksum("$GPRMC,123519*6a") == 1);
    assert(nmea_verify_checksum("$GPRMC,123518*6A") == 0);
    assert(nmea_verify_checksum("$GPRMC,123519*ZZ") == 0);
    assert(nmea_verify_checksum("$GPRMC,123519*6") == 0);
    assert(nmea_verify_checksum(NULL) == 0);
}

static void test_get_field(void) {
    char buf[32];
    const char *line = "$GPRMC,123519,A,1049.20*6A";

    assert(nmea_get_field(line, 0, buf, sizeof(buf)) == 0);
    assert(strcmp(buf, "$GPRMC") == 0);

    assert(nmea_get_field(line, 1, buf, sizeof(buf)) == 0);
    assert(strcmp(buf, "123519") == 0);

    assert(nmea_get_field(line, 3, buf, sizeof(buf)) == 0);
    assert(strcmp(buf, "1049.20") == 0);

    assert(nmea_get_field("$GPRMC,,A*00", 1, buf, sizeof(buf)) == 0);
    assert(strcmp(buf, "") == 0);

    assert(nmea_get_field(line, 10, buf, sizeof(buf)) == -1);
    assert(nmea_get_field(line, -1, buf, sizeof(buf)) == -1);
    assert(nmea_get_field(line, 1, buf, 4) == -1);
    assert(nmea_get_field(line, 1, buf, 0) == -1);
    assert(nmea_get_field(NULL, 0, buf, sizeof(buf)) == -1);
}

static void test_parse_coord(void) {
    double deg = 0.0;

    assert(nmea_parse_coord("1049.2000", 'N', &deg) == 0);
    assert(fabs(deg - 10.82) < 1e-6);

    assert(nmea_parse_coord("10637.8000", 'E', &deg) == 0);
    assert(fabs(deg - 106.63) < 1e-6);

    assert(nmea_parse_coord("3351.6000", 'S', &deg) == 0);
    assert(fabs(deg - (-33.86)) < 1e-6);

    assert(nmea_parse_coord("1060.0000", 'N', &deg) == -1); 
    assert(nmea_parse_coord("9100.0000", 'N', &deg) == -1); 
    assert(nmea_parse_coord("abc", 'N', &deg) == -1);
    assert(nmea_parse_coord("1049.2000", 'X', &deg) == -1);
    assert(nmea_parse_coord(NULL, 'N', &deg) == -1);
}

static void test_parse_rmc(void) {
    GpsFix fix = {0};

    assert(nmea_parse_rmc("$GPRMC,123519,A,1049.2000,N,10637.8000,E,022.4*3F", &fix) == 0);
    assert(fabs(fix.lat - 10.82) < 1e-6);
    assert(fabs(fix.lon - 106.63) < 1e-6);
    assert(fabs(fix.speed_knots - 22.4) < 1e-6);

    assert(nmea_parse_rmc("$GPRMC,123519,A,1049.2000,N,10637.8000,E,022.4*00", &fix) == -1);
    assert(nmea_parse_rmc("$GPRMC,123519,V,1049.2000,N,10637.8000,E,022.4*28", &fix) == -1);
    assert(nmea_parse_rmc("$GPGGA,123519,A,1049.2000,N,10637.8000,E,022.4*22", &fix) == -1);
    assert(nmea_parse_rmc(NULL, &fix) == -1);
    assert(nmea_parse_rmc("$GPRMC,123519,A,1049.2000,N,10637.8000,E,022.4*3F", NULL) == -1);
}

int main(void) {
    test_valid_start();
    test_compute_checksum();
    test_verify_checksum();
    test_get_field();
    test_parse_coord();
    test_parse_rmc();

    printf("All tests PASSED!\n");
    return 0;
}

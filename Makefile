CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c17 -g -fsanitize=address -Iinclude

test:	src/nmea.c tests/test_nmea.c include/nmea.h
	$(CC) $(CFLAGS)	src/nmea.c	tests/test_nmea.c -o test_nmea
	./test_nmea -lm

clean:
	rm -f test_nmea

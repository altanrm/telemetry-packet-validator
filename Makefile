CC = gcc
CFLAGS = -std=c99 -Wall -Wextra

all: telemetry

telemetry: src/main.c src/telemetry.c src/telemetry.h
	$(CC) $(CFLAGS) -o telemetry src/main.c src/telemetry.c

test_telemetry: tests/test_telemetry.c src/telemetry.c src/telemetry.h
	$(CC) $(CFLAGS) -Isrc -o test_telemetry tests/test_telemetry.c src/telemetry.c

run: telemetry
	./telemetry data/flight_log.csv

test: test_telemetry
	./test_telemetry

clean:
	rm -f telemetry test_telemetry

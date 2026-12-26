#ifndef TELEMETRY_H
#define TELEMETRY_H

/* One line of the flight log */
typedef struct {
    int seq;
    double time_s;
    double altitude_m;
    double speed_ms;
    double temp_c;
} Reading;

/* Reads one CSV line into r. Returns 1 if all 5 values were read, 0 if not. */
int parse_line(const char *line, Reading *r);

/* Returns NULL if the values look OK, otherwise a short text about the problem. */
const char *check_reading(const Reading *r);

#endif

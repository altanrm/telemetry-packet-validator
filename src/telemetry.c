#include <stdio.h>
#include "telemetry.h"

/* Limits for a small hobby rocket */
#define MIN_ALTITUDE 0.0
#define MAX_ALTITUDE 5000.0
#define MAX_SPEED 400.0
#define MIN_TEMP -40.0
#define MAX_TEMP 85.0

int parse_line(const char *line, Reading *r)
{
    int count = sscanf(line, "%d,%lf,%lf,%lf,%lf",
                       &r->seq, &r->time_s, &r->altitude_m, &r->speed_ms, &r->temp_c);
    return count == 5;
}

const char *check_reading(const Reading *r)
{
    if (r->altitude_m < MIN_ALTITUDE || r->altitude_m > MAX_ALTITUDE)
        return "altitude out of range";
    if (r->speed_ms < -MAX_SPEED || r->speed_ms > MAX_SPEED)
        return "speed out of range";
    if (r->temp_c < MIN_TEMP || r->temp_c > MAX_TEMP)
        return "temperature out of range";
    return NULL;
}

#include <stdio.h>
#include "telemetry.h"

int parse_line(const char *line, Reading *r)
{
    int count = sscanf(line, "%d,%lf,%lf,%lf,%lf",
                       &r->seq, &r->time_s, &r->altitude_m, &r->speed_ms, &r->temp_c);
    return count == 5;
}

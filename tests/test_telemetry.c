#include <stdio.h>
#include "telemetry.h"

static int failed = 0;

static void check(int condition, const char *name)
{
    if (condition) {
        printf("PASS  %s\n", name);
    } else {
        printf("FAIL  %s\n", name);
        failed++;
    }
}

int main(void)
{
    Reading r;

    check(parse_line("5,4.0,450.3,179.7,18.0", &r) == 1, "reads a normal line");
    check(r.seq == 5 && r.altitude_m > 450.2 && r.altitude_m < 450.4, "puts the values in the right fields");
    check(parse_line("41,40.0,ERR,-25.0,12.1", &r) == 0, "rejects text instead of a number");
    check(parse_line("95,94.0,180.0", &r) == 0, "rejects a line with missing values");

    parse_line("5,4.0,450.3,179.7,18.0", &r);
    check(check_reading(&r) == NULL, "accepts normal values");

    r.altitude_m = -35.0;
    check(check_reading(&r) != NULL, "flags a negative altitude");
    r.altitude_m = 450.3;

    r.temp_c = 512.0;
    check(check_reading(&r) != NULL, "flags an impossible temperature");
    r.temp_c = 18.0;

    r.speed_ms = 999.0;
    check(check_reading(&r) != NULL, "flags an impossible speed");

    printf("\n%d failed\n", failed);
    return failed == 0 ? 0 : 1;
}

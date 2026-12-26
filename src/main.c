#include <stdio.h>
#include <string.h>
#include "telemetry.h"

int main(int argc, char *argv[])
{
    const char *path = "data/flight_log.csv";
    if (argc > 1)
        path = argv[1];

    FILE *file = fopen(path, "r");
    if (file == NULL) {
        printf("Could not open %s\n", path);
        return 1;
    }

    char line[256];
    int line_number = 0;
    int valid = 0;
    int skipped = 0;

    double max_altitude = 0.0;
    double max_altitude_time = 0.0;
    double max_speed = 0.0;
    double temp_sum = 0.0;
    double first_time = 0.0;
    double last_time = 0.0;

    printf("Flight log: %s\n\n", path);

    while (fgets(line, sizeof(line), file) != NULL) {
        line_number++;
        if (line_number == 1)   /* first line is the header */
            continue;

        line[strcspn(line, "\r\n")] = '\0';
        if (line[0] == '\0')    /* empty line */
            continue;

        Reading r;
        if (!parse_line(line, &r)) {
            printf("Line %d skipped: could not read the values (%s)\n", line_number, line);
            skipped++;
            continue;
        }

        const char *problem = check_reading(&r);
        if (problem != NULL) {
            printf("Line %d skipped: %s (%s)\n", line_number, problem, line);
            skipped++;
            continue;
        }

        if (valid == 0)
            first_time = r.time_s;
        last_time = r.time_s;
        valid++;

        if (r.altitude_m > max_altitude) {
            max_altitude = r.altitude_m;
            max_altitude_time = r.time_s;
        }
        if (r.speed_ms > max_speed)
            max_speed = r.speed_ms;
        temp_sum += r.temp_c;
    }
    fclose(file);

    printf("\nSummary\n");
    printf("-------\n");
    printf("Readings        : %d\n", valid + skipped);
    printf("Valid           : %d\n", valid);
    printf("Skipped         : %d\n", skipped);
    if (valid > 0) {
        printf("Max altitude    : %.1f m at %.1f s\n", max_altitude, max_altitude_time);
        printf("Max speed       : %.1f m/s\n", max_speed);
        printf("Flight time     : %.1f s\n", last_time - first_time);
        printf("Avg temperature : %.1f C\n", temp_sum / valid);
    }
    return 0;
}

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

        valid++;
    }
    fclose(file);

    printf("Valid: %d, skipped: %d\n", valid, skipped);
    return 0;
}

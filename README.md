# Telemetry Packet Validator

[![CI](https://github.com/altanrm/telemetry-packet-validator/actions/workflows/ci.yml/badge.svg)](https://github.com/altanrm/telemetry-packet-validator/actions/workflows/ci.yml)

A small C program that reads the flight log of a model rocket from a CSV file, skips the lines with broken or impossible values and prints a short summary of the flight.

Every second the rocket sends its altitude, speed and temperature. Some lines arrive broken, so before using the data the program checks each line.

## What it does

- reads the log line by line
- skips lines it can't read (text instead of a number, missing values)
- skips values that can't be right (negative altitude, 512 °C, a speed of 999 m/s)
- prints the maximum altitude, maximum speed, flight time and average temperature

## Data

```text
seq,time_s,altitude_m,speed_ms,temp_c
5,4.0,450.3,179.7,18.0
```

The sample file in `data/flight_log.csv` is made up: 100 seconds of a flight up to about 1900 m, with 5 broken lines on purpose.

## Running it

You need gcc and make (Linux, macOS, or WSL on Windows).

```bash
make run     # build and run on the sample flight
make test    # run the tests
```

Without make:

```bash
gcc -std=c99 -o telemetry src/main.c src/telemetry.c
./telemetry data/flight_log.csv
```

## Output

```text
Flight log: data/flight_log.csv

Line 15 skipped: altitude out of range (14,13.0,-35.0,82.0,10.7)
Line 30 skipped: temperature out of range (29,28.0,1789.5,-25.0,512.0)
Line 42 skipped: could not read the values (41,40.0,ERR,-25.0,11.5)
Line 78 skipped: speed out of range (77,76.0,589.5,999.0,16.9)
Line 96 skipped: could not read the values (95,94.0,139.5)

Summary
-------
Readings        : 101
Valid           : 96
Skipped         : 5
Max altitude    : 1922.6 m at 21.0 s
Max speed       : 180.0 m/s
Flight time     : 100.0 s
Avg temperature : 14.5 C
```

## Files

```text
src/telemetry.h, telemetry.c   reading one line and checking its values
src/main.c                     reads the file and prints the summary
tests/test_telemetry.c         small tests for parsing and checking
data/flight_log.csv            sample flight
```

## Ideas for later

- a checksum on each line to catch corrupted data
- finding missing or repeated sequence numbers
- writing the valid readings to a new file

## How this was made

This is a personal project. I chose the problem it solves and decided what it should do, based on the areas I want to work in. I built it with help from Claude (Anthropic's AI assistant): we talked through the design and exchanged ideas as the project moved forward, and I got Claude's help with the code and tests wherever I needed it, which in practice was a large part of them. Every change is built and tested automatically on GitHub Actions. If something looks wrong or you have a question, feel free to open an issue.

## License

MIT, see [LICENSE](LICENSE).

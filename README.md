# C Log Analyzer (CLI)

A lightweight command-line log analysis tool written in C that parses system or access log files, counts log severity levels, and filters lines by keyword or IP address.

## Features
- Counts `INFO`, `WARNING`, `ERROR`, and `CRITICAL` entries in a log file.
- Optional line filtering by specific keyword or IP address.
- Fast line-by-line parsing using standard C file I/O and string processing.

## Build
Compile the program using `gcc`:

```bash
gcc log_analyzer.c -o log_analyzer

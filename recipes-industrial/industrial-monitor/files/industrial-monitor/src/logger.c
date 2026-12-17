#define _POSIX_C_SOURCE 200809L

#include "config.h"
#include "logger.h"

#include <stdarg.h>
#include <stdio.h>
#include <time.h>

int log_event(const char *fmt, ...)
{
    FILE *fp;
    time_t now;
    struct tm tm_now;
    char timestamp[32];
    va_list args;

    fp = fopen(LOG_FILE_PATH, "a");
    if (fp == NULL)
        return -1;

    now = time(NULL);
    localtime_r(&now, &tm_now);
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", &tm_now);

    fprintf(fp, "[%s] ", timestamp);

    va_start(args, fmt);
    vfprintf(fp, fmt, args);
    va_end(args);

    fprintf(fp, "\n");
    fclose(fp);
    return 0;
}

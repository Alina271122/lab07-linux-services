/*
 * current_time_79_8 — записує поточну дату й час у лог-файл.
 * Лабораторна робота №7, група 79, варіант 8 (Копачова А. Е.)
 *
 * Використання:
 *   current_time_79_8            -> пише у $HOME/current_time_79_8.log
 *   current_time_79_8 <файл>     -> пише у вказаний файл
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <errno.h>
#include <unistd.h>

#define DEFAULT_LOG_NAME "current_time_79_8.log"

int main(int argc, char *argv[])
{
    char path[1024];

    if (argc > 1) {
        snprintf(path, sizeof(path), "%s", argv[1]);
    } else {
        const char *home = getenv("HOME");
        if (home == NULL || home[0] == '\0')
            home = "/tmp";
        snprintf(path, sizeof(path), "%s/%s", home, DEFAULT_LOG_NAME);
    }

    time_t now = time(NULL);
    if (now == (time_t)-1) {
        perror("time");
        return EXIT_FAILURE;
    }

    struct tm *lt = localtime(&now);
    if (lt == NULL) {
        perror("localtime");
        return EXIT_FAILURE;
    }

    char stamp[64];
    if (strftime(stamp, sizeof(stamp), "%Y-%m-%d %H:%M:%S", lt) == 0) {
        fprintf(stderr, "strftime: buffer too small\n");
        return EXIT_FAILURE;
    }

    FILE *fp = fopen(path, "a");
    if (fp == NULL) {
        fprintf(stderr, "Cannot open %s: %s\n", path, strerror(errno));
        return EXIT_FAILURE;
    }

    fprintf(fp, "[%s] current_time_79_8 (pid %d): поточний час записано\n",
            stamp, (int)getpid());

    if (fclose(fp) != 0) {
        perror("fclose");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}

/**
 * Autores:
    Rodrigo Marques fc58237
    Chaquil Lewis   fc58812
    Ricardo Braz    fc58184
*/

#include "log.h"

void log_operation(const char* filename, const char* operation, const char* arguments) {
    FILE* file = fopen(filename, "a");
    if (!file) {
        perror("Failed to open log file");
        return;
    }

    struct timespec ts;
    clock_gettime(CLOCK_REALTIME, &ts); //Erro no CLOCK_REALTIME
    struct tm* tm_info = localtime(&ts.tv_sec);

    char time_buffer[30];
    strftime(time_buffer, 30, "%d/%m/%Y_%H:%M:%S", tm_info);
    fprintf(file, "%s.%03ld %s %s\n", time_buffer, ts.tv_nsec / 1000000, operation, arguments);

    fclose(file);
}
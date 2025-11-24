/**
 * Autores:
    Rodrigo Marques fc58237
    Chaquil Lewis   fc58812
    Ricardo Braz    fc58184
*/

#include "configuration.h"
#include <stdio.h> 

void read_config_file(char* filename, struct configuration* config){
    FILE *file = fopen(filename, "r");  
    if (file == NULL){
        perror("file_reading_error");
        exit(EXIT_FAILURE);
    }
     
    if(fscanf(file, "%d", &config->max_ads) != 1 ||
    fscanf(file, "%d", &config->buffer_size) != 1 ||
    fscanf(file, "%d", &config->num_patients) != 1 ||
    fscanf(file, "%d", &config->num_receptionists)!= 1 ||
    fscanf(file, "%d", &config->num_doctors) != 1 || 
    fscanf(file, "%s", config->log_filename) != 1 ||
    fscanf(file, "%s", config->statistics_filename) != 1 ||
    fscanf(file, "%d", &config->alarm_time) != 1){
        perror("configuration_file_reading_error");
        fclose(file);
        exit(EXIT_FAILURE);
    }
    fclose(file);
}
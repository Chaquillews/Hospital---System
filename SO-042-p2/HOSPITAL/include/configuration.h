/**
 * Autores:
    Rodrigo Marques fc58237
    Chaquil Lewis   fc58812
    Ricardo Braz    fc58184
*/

#include "main.h"
#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>

/** Estrutura que guarda as configuracoes presentes 
 * em 'config.txt' passado na execucao do programa
*/
struct configuration {
    int max_ads;
    int buffer_size;
    int num_patients;
    int num_receptionists;
    int num_doctors;
    char log_filename[100];
    char statistics_filename[100];
    int alarm_time;
};

/**
 * Função que lê o ficheiro de entrada e armazena os valores apropriados 
 * na estrutura data_container.
*/
void read_config_file(char* filename, struct configuration* config);

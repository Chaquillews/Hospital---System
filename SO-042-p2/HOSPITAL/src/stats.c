/**
 * Autores:
    Rodrigo Marques fc58237
    Chaquil Lewis   fc58812
    Ricardo Braz    fc58184
*/

#include <stdio.h>
#include "stats.h"
#include "main.h"

void write_stats(struct data_container* data, char* filename){
    FILE* file = fopen(filename, "a");
    if (!file) {
        perror("Failed to open stats file");
        return;
    }
    int i;
    for(i=0;i < data->n_patients;i++)
        fprintf(file, "Patient %d processou %d admissao\n", data->patient_pids[i], data->patient_stats[i]);
    for(i=0;i < data->n_receptionists;i++)
        fprintf(file, "Receptionist %d processou %d admissao\n", data->receptionist_pids[i], data->receptionist_stats[i]);
    for(i=0;i < data->n_doctors;i++)
        fprintf(file, "Doctor %d processou %d admissao\n", data->doctor_pids[i], data->doctor_stats[i]);
    if (data->patient_stats[0] == 0)
    {
        fprintf(file, "Nenhuma Admission processada\n");
        fclose(file);
        return;
    }
    
    for(i=0;i < data->max_ads;i++){
        fprintf(file, "Admission %d processada\n", data->results[i].id);
        if (data->results[i].id > data->results[i+1].id || data->results[i+1].id == 0) 
        {
            fclose(file);
            return;
        }
    }
    
    fclose(file);
}

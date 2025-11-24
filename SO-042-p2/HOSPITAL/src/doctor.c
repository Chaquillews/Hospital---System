/**
 * Autores:
    Rodrigo Marques fc58237
    Chaquil Lewis   fc58812
    Ricardo Braz    fc58184
*/

#include "doctor.h"
#include "memory.h"
#include "main.h"
#include "synchronization.h" 
#include "hosptime.h"
#include <stdio.h>
#include <stdlib.h>

/**
 * Funcao da fase 2 do projeto
*/
int execute_doctor(int doctor_id, struct data_container* data, struct communication* comm, struct semaphores* sems) {
    int num_ads = 0;
   
    while (1) {
        struct admission ad;

        doctor_receive_admission(&ad, doctor_id, data, comm, sems);

        if (*(data->terminate) == 1){
            // alterado na parte 2, verificar se funciona
            return num_ads; 
        }

        if (ad.id != -1 && *(data->terminate) == 0){

            doctor_received(&ad);

            doctor_process_admission(&ad, doctor_id, data, sems);
            num_ads++;
        }
    }
    
    return num_ads;
}

/**
 * Funcao da fase 2 do projeto
*/
void doctor_receive_admission(struct admission* ad, int doctor_id, struct data_container* data, struct communication* comm, struct semaphores* sems){
    if (*(data->terminate) == 1){
        //ad->id = -1;
        return;
    }
    
    consume_begin(sems->receptionist_doctor);
    // semaphore_lock(sems->receptionist_stats_mutex);
    read_receptionist_doctor_buffer(comm->receptionist_doctor, doctor_id, data->buffers_size, ad);
    // semaphore_unlock(sems->receptionist_stats_mutex);
    consume_end(sems->receptionist_doctor);

    if(ad->id < 0){
        produce_begin(sems->receptionist_doctor);
        produce_end(sems->receptionist_doctor);
    }
}

/**
 * Funcao da fase 2 do projeto
*/
void doctor_process_admission(struct admission* ad, int doctor_id, struct data_container* data, struct semaphores* sems){
    ad->receiving_doctor = doctor_id;

    // Implementacao que faltava na primeira parte
     if(ad->id >= data->max_ads)
        ad->status = 'A';
    else
        ad->status = 'N';

    (data->doctor_stats[doctor_id])++;

    // um update na admissão na "data structure"
    // alteracao de doctor_stats_mutex para results_mutex
    semaphore_lock(sems->results_mutex);
    data->results[ad->id] = *ad;
    semaphore_unlock(sems->results_mutex);    
}
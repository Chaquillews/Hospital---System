/**
 * Autores:
    Rodrigo Marques fc58237
    Chaquil Lewis   fc58812
    Ricardo Braz    fc58184
*/

#include "patient.h"
#include "memory.h"
#include "synchronization.h" 
#include "hosptime.h"
#include <stdlib.h>
#include <stdio.h>

/**
 * Funcao da fase 2 do projeto
*/
int execute_patient(int patient_id, struct data_container* data, struct communication* comm, struct semaphores* sems){
    int num_ads = 0;

    while (1){

        struct admission ad;

        patient_receive_admission(&ad, patient_id, data, comm, sems); // Alteracao -- adicionado semaforo sems

        if (ad.id != -1 && *(data->terminate) == 0){

            patient_received(&ad);

            patient_process_admission(&ad, patient_id, data, sems); // Alteracao -- adicionado semaforo sems

            patient_send_admission(&ad, data, comm, sems); // Alteracao -- adicionado semaforo sems

            num_ads++;
        }

        if (*(data->terminate) == 1){
            return num_ads;
        }

    }
    
}

/**
*/
void patient_receive_admission(struct admission* ad, int patient_id, struct data_container* data, struct communication* comm, struct semaphores* sems){
    if (*(data->terminate) == 1){
        ad->id = -1;
        return;
    }

    // Bloqueando o semáforo para o acesso ao buffer
    //semaphore_lock(sems->main_patient->full);
    //semaphore_lock(sems->main_patient->mutex);

    consume_begin(sems->main_patient);
    read_main_patient_buffer(comm->main_patient, patient_id, data->buffers_size, ad);
    consume_end(sems->main_patient);
    // Liberando o semáforo
    //semaphore_unlock(sems->main_patient->mutex);
    //semaphore_unlock(sems->main_patient->empty);
    // Para dar reset - nah sei se necessario
    if(ad->id < 0){
        produce_begin(sems->main_patient);
        produce_end(sems->main_patient);
    }
}

/**
*/
void patient_process_admission(struct admission* ad, int patient_id, struct data_container* data, struct semaphores* sems){  
    ad->receiving_patient = patient_id;
    ad->status = 'P';
    data->patient_stats[patient_id]++;

    // um update na admissão na "data structure"
    semaphore_lock(sems->results_mutex);
    data->results[ad->id] = *ad; 
    semaphore_unlock(sems->results_mutex);
}

/**
*/
void patient_send_admission(struct admission* ad, struct data_container* data, struct communication* comm, struct semaphores* sems){
    produce_begin(sems->patient_receptionist);
    write_patient_receptionist_buffer(comm->patient_receptionist, data->buffers_size, ad);
    produce_end(sems->patient_receptionist);
}
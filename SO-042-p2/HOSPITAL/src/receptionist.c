/**
 * Autores:
    Rodrigo Marques fc58237
    Chaquil Lewis   fc58812
    Ricardo Braz    fc58184
*/

#include "receptionist.h"
#include "memory.h"
#include "synchronization.h" // verificar se eh necessario aqui ou se pode-se apenas usar sem chamar
#include "hosptime.h"
#include <stdlib.h>
#include <stdio.h>

/**
 * Funcao da fase 2 do projeto
*/
int execute_receptionist(int receptionist_id, struct data_container* data, struct communication* comm, struct semaphores* sems){
    int num_ads = 0;

    while (1){
        struct admission ad;
        //consume_begin(sems->patient_receptionist); // Comeca o processo de consumir do patient_receptionist buffer
        receptionist_receive_admission(&ad, data, comm, sems);
        //consume_end(sems->patient_receptionist); // Termina o processo de consumir do patient_receptionist buffer

        if (ad.id != -1 && *(data->terminate) == 0){

            receptionist_received(&ad);
            
            receptionist_process_admission(&ad, receptionist_id, data, sems);

            //produce_begin(sems->receptionist_doctor); // Inicia o processo de produzir para receptionist_doctor buffer

            receptionist_send_admission(&ad, data, comm, sems);

            //produce_end(sems->receptionist_doctor); // End producing para receptionist_doctor buffer
            num_ads++;
        }
        if (*(data->terminate) == 1){
        return num_ads;
        }
    }
    
}

/**
 * Funcao da fase 2 do projeto
*/
void receptionist_receive_admission(struct admission* ad, struct data_container* data, struct communication* comm, struct semaphores* sems){
    if (*(data->terminate) == 1){
        return;
    }
    // Funcao que inicia o processo de consumir, fazendo sem_wait nos semaforos corretos da estrutura passada em argumento
    consume_begin(sems->patient_receptionist); // Comeca o processo de consumir do patient_receptionist buffer
    // Funcao usada na fase 1
    read_patient_receptionist_buffer(comm->patient_receptionist, data->buffers_size, ad);
    // Funcao que termina o processo de consumir, fazendo sem_post nos semaforos corretos da estrutura passada em argumento
    consume_end(sems->patient_receptionist); // Termina o processo de consumir do patient_receptionist buffer

    // Para dar reset - nah sei se necessario
    if(ad->id < 0){
        produce_begin(sems->patient_receptionist);
        produce_end(sems->patient_receptionist);
    }
}

/**
 * Funcao da fase 2 do projeto
 * Esta funcao agora integra sincronizacao de semaforo para 
 * garantir assim o acesso seguro a dados compartilhados
*/

void receptionist_process_admission(struct admission* ad, int receptionist_id, struct data_container* data, struct semaphores* sems){
    // Funcao que faz wait a um semaforo
    // semaphore_lock(sems->patient_stats_mutex); // Faz lock do acesso aos stats do patient
    // Parte usada na fase 1
    ad->receiving_receptionist = receptionist_id;
    ad->status = 'R';
    data->receptionist_stats[receptionist_id]++;
    // Funcao que faz post a um semaforo
    // semaphore_unlock(sems->patient_stats_mutex); // Faz unlock do acesso aos stats do patient

    // Funcao que faz wait a um semaforo
    semaphore_lock(sems->results_mutex); // Faz lock do acesso aos results
    // Parte usada na fase 1
    data->results[ad->id] = *ad;
    // Funcao que faz post a um semaforo
    semaphore_unlock(sems->results_mutex); // Faz unlock do acesso aos results
}

/**
 * Funcao da fase 2 do projeto
*/
void receptionist_send_admission(struct admission* ad, struct data_container* data, struct communication* comm, struct semaphores* sems){
    // Funcao que inicia processo de produzir
    produce_begin(sems->receptionist_doctor); // Faz lock do acesso ao receptionist_doctor buffer
    // Funcao usada na fase 1
    write_receptionist_doctor_buffer(comm->receptionist_doctor, data->buffers_size, ad);
    // Funcao que finaliza processo de produzir
    produce_end(sems->receptionist_doctor); // Faz unlock do acesso ao receptionist_doctor buffer

}
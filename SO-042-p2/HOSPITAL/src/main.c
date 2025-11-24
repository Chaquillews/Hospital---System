/**
 * Autores:
    Rodrigo Marques fc58237
    Chaquil Lewis   fc58812
    Ricardo Braz    fc58184
*/

#define MAX_FILENAME_SIZE 100
#define _GNU_SOURCE 
#include "main.h"
#include "process.h"
#include "memory.h"
#include "hosptime.h"
#include "hospsignal.h"
#include "configuration.h"
#include "log.h"
#include "stats.h"
#include "synchronization.h"
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

int main(int argc, char* argv[]) {
    
    //iniciar data structures
    struct data_container* data     = allocate_dynamic_memory(sizeof(struct data_container));
    struct communication* comm      = allocate_dynamic_memory(sizeof(struct communication));
    comm->main_patient              = allocate_dynamic_memory(sizeof(struct circular_buffer));
    comm->patient_receptionist      = allocate_dynamic_memory(sizeof(struct rnd_access_buffer));
    comm->receptionist_doctor       = allocate_dynamic_memory(sizeof(struct circular_buffer));

    // NEW ********************************
    struct semaphores* sems         = allocate_dynamic_memory(sizeof(struct semaphores));
    sems->main_patient              = allocate_dynamic_memory(sizeof(struct prodcons));
    sems-> patient_receptionist     = allocate_dynamic_memory(sizeof(struct prodcons));
    sems-> receptionist_doctor      = allocate_dynamic_memory(sizeof(struct prodcons));
    // END ********************************

    main_args(argc, argv, data);
    allocate_dynamic_memory_buffers(data);
    create_shared_memory_buffers(data, comm);
    create_semaphores(data, sems); // -- NEW 
    launch_processes(data, comm, sems); // -- NEW -- sems
    user_interaction(data, comm, sems); // -- NEW -- sems
    //end_execution(&data, &comm);

    //Release memory before terminating
    deallocate_dynamic_memory(data);
    deallocate_dynamic_memory(comm->main_patient);
    deallocate_dynamic_memory(comm->patient_receptionist);
    deallocate_dynamic_memory(comm->receptionist_doctor);
    deallocate_dynamic_memory(comm);

    // NEW ********************************
    deallocate_dynamic_memory(sems->main_patient);
    deallocate_dynamic_memory(sems-> patient_receptionist);
    deallocate_dynamic_memory(sems-> receptionist_doctor);
    deallocate_dynamic_memory(sems);
    // END ********************************

    return 0; // -- Nao sei se devo retirar isto
} 

/**
 * Alterado para a fase 2
*/
void main_args(int argc, char* argv[], struct data_container* data) {
    // Verifica se o numero de argumentos eh suficiente
    if (argc != 2) {
        // Mudar mensagem para algo mais legivel
        perror("Argumentos invalidos:\n"
        "Exemplo: ./hOSpital config.txt\n");
        exit(EXIT_FAILURE);
    }
    struct configuration* config = malloc(sizeof(struct configuration));

    read_config_file(argv[1], config);

    //data->log_filename          = allocate_dynamic_memory(sizeof(char) * MAX_FILENAME_SIZE);
    //data->statistics_filename   = allocate_dynamic_memory(sizeof(char) * MAX_FILENAME_SIZE);
        
    data->max_ads               = config->max_ads;
    data->buffers_size          = config->buffer_size;
    data->n_patients            = config->num_patients;
    data->n_receptionists       = config->num_receptionists;
    data->n_doctors             = config->num_doctors;
    data->alarm_time            = config->alarm_time;
    // strcpy -- copia da direita para a esquerda
    strcpy(data->log_filename, config->log_filename);
    strcpy(data->statistics_filename, config->statistics_filename);

    //free(config->log_filename);
    //free(config->statistics_filename);
    free(config);

    /*
    ------- Codigo da parte 1 que perde a funcionalidade na parte 2
    // Converte os argumentos dados para inteiros e atribui aos campos correspondentes da data_container
    data->max_ads = atoi(argv[1]);
    data->buffers_size = atoi(argv[2]);
    data->n_patients = atoi(argv[3]);
    data->n_receptionists = atoi(argv[4]);
    data->n_doctors = atoi(argv[5]);
    */
}

/**
 * Nao Alterado
*/
void allocate_dynamic_memory_buffers(struct data_container* data) {
    // Aloca memoria dinamicamente para os arrays *_pids
    // Aloca memoria para armazenar um numero especifico de elementos, 
    // determinado pelas variaveis n_patients, n_receptionists e n_doctors

    size_t n_patients       = data->n_patients;
    size_t n_receptionists  = data->n_receptionists;
    size_t n_doctors        = data->n_doctors;

    data->patient_pids      = allocate_dynamic_memory(n_patients * sizeof(int));
    data->receptionist_pids = allocate_dynamic_memory(n_receptionists * sizeof(int));
    data->doctor_pids       = allocate_dynamic_memory(n_doctors * sizeof(int));

    // Aloca memoria dinamicamente para os arrays *_stats
    data->patient_stats     = allocate_dynamic_memory(n_patients * sizeof(int));
    data->receptionist_stats= allocate_dynamic_memory(n_receptionists * sizeof(int));
    data->doctor_stats      = allocate_dynamic_memory(n_doctors * sizeof(int));
}

/**
 * Nao alterado
*/
void create_shared_memory_buffers(struct data_container* data, struct communication* comm) {
    // Cria memoria compartilhada para main_patient
    comm->main_patient->buffer          = create_shared_memory(STR_SHM_MAIN_PATIENT_BUFFER, data->buffers_size * sizeof(struct admission));
    comm->main_patient->ptrs            = create_shared_memory(STR_SHM_MAIN_PATIENT_PTR, data->buffers_size * sizeof(struct pointers));
    // Cria memoria partilhada para patient_receptionist
    comm->patient_receptionist->buffer  = create_shared_memory(STR_SHM_PATIENT_RECEPT_BUFFER, data->buffers_size * sizeof(struct admission));
    comm->patient_receptionist->ptrs    = create_shared_memory(STR_SHM_PATIENT_RECEPT_PTR, data->buffers_size * sizeof(int));
    // Cria memoria partilhada para receptionist_doctor
    comm->receptionist_doctor->buffer   = create_shared_memory(STR_SHM_RECEPT_DOCTOR_BUFFER, data->buffers_size * sizeof(struct admission));
    comm->receptionist_doctor->ptrs     = create_shared_memory(STR_SHM_RECEPT_DOCTOR_PTR, data->buffers_size * sizeof(struct pointers));
    // Cria memoria partilhada para results
    data->results                       = create_shared_memory(STR_SHM_RESULTS, MAX_RESULTS * sizeof(struct admission));
    // Cria memoria partilhada para terminate
    data->terminate                     = create_shared_memory(STR_SHM_TERMINATE, sizeof(int));
    // Verifica se alguma alocacao falhou
    if (comm->main_patient == NULL || comm->patient_receptionist == NULL || 
        comm->receptionist_doctor == NULL || data->results == NULL || data->terminate == NULL) {
        fprintf(stderr, "Erro ao criar memoria partilhada\n");
        exit(EXIT_FAILURE);
    }
}

/**
 * Ligeiramente alterado para a fase 2 (foi adicionado sems)
*/
void launch_processes(struct data_container* data, struct communication* comm, struct semaphores* sems) {
    // Numero de patients, receptionists e doctors
    // Sao atribuidos os valores a essas variaveis locais para:
    // O codigo ser mais legivel, facilitar a manutencao (se necessario)
    // e porque ler a variavel local eh mais rapido do que ler a variavel de uma struct (i think)
    int n_patients = data->n_patients;
    int n_receptionists = data->n_receptionists;
    int n_doctors = data->n_doctors;
    // Inicia processos para patients
    for (int i = 0; i < n_patients; i++) {
        data->patient_pids[i]       = launch_patient(i, data, comm, sems);
    }
    // Inicia processos para receptionists
    for (int i = 0; i < n_receptionists; i++) {
        data->receptionist_pids[i] = launch_receptionist(i, data, comm, sems);
    }
    // Inicia processos para doctors
    for (int i = 0; i < n_doctors; i++) {
        data->doctor_pids[i]        = launch_doctor(i, data, comm, sems);
    }
}

/**
 * Ligeiramente alterado para a fase 2 (foi adicionado sems)
*/
void user_interaction(struct data_container* data, struct communication* comm, struct semaphores* sems) {
    // Quando se coloca uma string adjacente a outra, o compilador concatena numa unica string
    printf("Bem-vindo ao HOSPITAL!\n"
            "Comandos que estao disponiveis:\n"
            "- ad paciente medico: Cria uma nova admissao\n"
            "- info id: Verifica o estado de uma admissao\n"
            "- help: Imprime informacao sobre os comandos disponiveis\n"
            "- end: Termina o execucao do HOSPITAL\n"
            "- status: Exibe o estado geral do HOSPITAL\n");
    // Inicializa o contador de admissoes de acordo com o forum de duvidas       
    int ad_counter = 0; 

    setup_signal_handler(data, comm, sems);

    while (1) {
        char input[8];
        printf("Introduza um dos comandos disponiveis:\n");
        scanf("%s", input);
        // strcmp (string.h) compara duas strings
        if (strcmp(input, "ad") == 0) {
            // usa-se o & para obrer o endereco e passa-lo como argumento
            create_request(&ad_counter, data, comm, sems);
        } else if (strcmp(input, "info") == 0) {
            read_info(data, sems);
        } else if (strcmp(input, "help") == 0) {
            log_operation(data->log_filename, "help", "");
            printf("Comandos que estao disponiveis:\n"
                    "- ad paciente medico: Cria uma nova admissao\n"
                    "- info id: Verifica o estado de uma admissao\n"
                    "- help: Imprime informacao sobre os comandos disponiveis\n"
                    "- end: Termina o execucao do HOSPITAL\n"
                    "- status: Exibe o estado geral do HOSPITAL\n");
        } else if (strcmp(input, "status") == 0) {
            log_operation(data->log_filename, "status", "");
            print_status(data, sems);
        } else if (strcmp(input, "end") == 0) {
            log_operation(data->log_filename, "end", "");
            end_execution(data, comm, sems);
            // Sai do loop
            //break;
            // Termina imediatamente a funcao user_interaction
            return;
        } else {
            printf("Comando invalido. Escreva 'help' para verificar os comandos disponiveis.\n");
        }
    }
}
/**
 * Modificado para a fase 2
*/
void create_request(int* ad_counter, struct data_container* data, struct communication* comm, struct semaphores* sems) {
    if(*ad_counter == data->max_ads){
        perror("Tamanho maximo de Admissoes atingido");
        return;
    }
    size_t patient, doctor;
    char patient_doctor_1[5];
    char patient_doctor_2[5];
    // Formato especifico para size_t
    scanf(" %zu %zu", &patient, &doctor);

    sprintf(patient_doctor_1, "%zu ", patient);
    strcat(patient_doctor_2, patient_doctor_1);
    sprintf(patient_doctor_1, "%zu", doctor);
    strcat(patient_doctor_2, patient_doctor_1);

    log_operation(data->log_filename, "ad", patient_doctor_2);

    struct admission ad;
    ad.id = *ad_counter;

    // Aqui assumes.se que o indice de input do utilizador comeca do 0
    ad.requesting_patient = (data->patient_pids)[patient]; 
    ad.requested_doctor = (data->doctor_pids)[doctor];
    // Indica que a admissao foi iniciada pela main
    ad.status = 'M';
    // NEW
    semaphore_lock(sems->results_mutex);
    // Coloca admission nos resultados
    (data->results)[ad.id] = ad;
    // NEW
    semaphore_unlock(sems->results_mutex);

    // NEW
    start_admission(&ad);
    // NEW
    produce_begin(sems->main_patient);
    // Escreve ad no buffer de memoria partilhada
    write_main_patient_buffer(comm->main_patient, data->buffers_size, &ad);
    // NEW
    produce_end(sems->main_patient);
    // escreve id do ad e incrementa ad_counter
    // Isto vai aparecer antes da confirmacao do processo filho aparecer
    printf("Admissao criada %d!\n", ad.id); 
    *ad_counter = *ad_counter + 1;
}

// Comentario da fase 1
/*printf("Ad info: %c\n", atual.status);
        printf("Pedindo patient id: %d\n", atual.requesting_patient);
        printf("Pedindo doctor id: %d\n", atual.requested_doctor);
        printf("Recebendo patient id: %d\n", atual.receiving_patient);
        printf("Recebendo receptionist id: %d\n", atual.receiving_receptionist);
        printf("Recebendo doctor id: %d\n", atual.receiving_doctor);
*/
/**
 * Alterado para fase 2
*/
void read_info(struct data_container* data, struct semaphores* sems) {
    size_t ad_id;
    scanf(" %zu", &ad_id);

    char* size_t_to_string;
    
    // Usa asprintf para passar de size_t para string com memoria alocada dinamicamente
    asprintf(&size_t_to_string, "%zu", ad_id);

    log_operation(data->log_filename, "info", size_t_to_string);

    // Libertar a memoria alocada dinamicameNte
    free(size_t_to_string);

    if((data->results)[ad_id].id != -1){

        semaphore_lock(sems->results_mutex);
        struct admission atual = (data->results)[ad_id];
        printf("Ad info: %c\n", atual.status);
        printf("Pedindo patient id: %d\n", atual.requesting_patient);
        printf("Pedindo doctor id: %d\n", atual.requested_doctor);
        printf("Recebendo patient id: %d\n", atual.receiving_patient);
        printf("Recebendo receptionist id: %d\n", atual.receiving_receptionist);
        printf("Recebendo doctor id: %d\n", atual.receiving_doctor);
        semaphore_unlock(sems->results_mutex);
        /* ---- Usado na fase 1 ----
        printf("\nA admissão %d com estado %c requisitada pelo paciente %d ao médico %d, foi enviada ao paciente!\n", 
        ad_id,
        atual.status, 
        atual.requesting_patient, 
        atual.requested_doctor);
        */
    }
}

/**
 * Nao Alterado
*/
void print_status(struct data_container* data, struct semaphores* sems) {
    printf("max_ads: %d\n", data->max_ads);
    printf("buffers_size: %d\n", data->buffers_size);
    printf("n_patients: %d\n", data->n_patients);
    printf("n_receptionists: %d\n", data->n_receptionists);
    printf("n_doctors: %d\n", data->n_doctors);
    
    printf("patient_pids: [");
    for (int i = 0; i < data->n_patients; ++i) {
        printf("%d", data->patient_pids[i]);
        if (i < data->n_patients - 1) {
            printf(", ");
        }
    }
    printf("]\n");
    
    printf("receptionist_pids: [");
    for (int i = 0; i < data->n_receptionists; ++i) {
        printf("%d", data->receptionist_pids[i]);
        if (i < data->n_receptionists - 1) {
            printf(", ");
        }
    }
    printf("]\n");
    
    printf("doctor_pids: [");
    for (int i = 0; i < data->n_doctors; ++i) {
        printf("%d", data->doctor_pids[i]);
        if (i < data->n_doctors - 1) {
            printf(", ");
        }
    }
    printf("]\n");
    
    printf("patient_stats: [");
    for (int i = 0; i < data->n_patients; ++i) {
        printf("%d", data->patient_stats[i]);
        if (i < data->n_patients - 1) {
            printf(", ");
        }
    }
    printf("]\n");
    
    printf("receptionist_stats: [");
    for (int i = 0; i < data->n_receptionists; ++i) {
        printf("%d", data->receptionist_stats[i]);
        if (i < data->n_receptionists - 1) {
            printf(", ");
        }
    }
    printf("]\n");
    
    printf("doctor_stats: [");
    for (int i = 0; i < data->n_doctors; ++i) {
        printf("%d", data->doctor_stats[i]);
        if (i < data->n_doctors - 1) {
            printf(", ");
        }
    }
    printf("]\n");
    
    printf("results: [");
    for (int i = 0; i < data->max_ads; ++i) {
        printf("%d", data->results[i].id);
        if (i < data->max_ads - 1) {
            printf(", ");
        }
    }
    printf("]\n");
    
    printf("terminate: %d\n", *data->terminate);
}

/**
 * Modificado para a fase 2
*/
void end_execution(struct data_container* data, struct communication* comm, struct semaphores* sems) {
    // ANTIGO
    *(data->terminate) = 1;
    // NEW
    wakeup_processes(data, sems);
    // ANTIGO
    wait_processes(data);
    // NEW
    semaphore_lock(sems->results_mutex);
    // ANTIGO
    write_statistics(data);
    write_stats(data, data->statistics_filename);
    // NEW
    semaphore_unlock(sems->results_mutex);
    // NEW
    destroy_semaphores(sems); // Nao tenho a certeza de usar isto aqui
    // ANTIGO
    destroy_memory_buffers(data, comm);
}

/**
 * Nao Alterado
*/
void wait_processes(struct data_container* data) {
    int i;
    for(i=0; i < data->n_patients; i++)
        data->patient_stats[i]      = wait_process(data->patient_pids[i]);
    for(i=0; i < data->n_receptionists; i++)
        data->receptionist_stats[i] = wait_process(data->receptionist_pids[i]);
    for(i=0; i < data->n_doctors; i++)
        data->doctor_stats[i]       = wait_process(data->doctor_pids[i]);
}

/**
 * Implementacao da fase 1 --- Nao implementa stats
*/
void write_statistics(struct data_container* data) {
    int i;
    for(i=0;i < data->n_patients;i++)
        printf("Patient %d processou %d admissao\n", data->patient_pids[i], data->patient_stats[i]);
    for(i=0;i < data->n_receptionists;i++)
        printf("Receptionist %d processou %d admissao\n", data->receptionist_pids[i], data->receptionist_stats[i]);
    for(i=0;i < data->n_doctors;i++)
        printf("Doctor %d processou %d admissao\n", data->doctor_pids[i], data->doctor_stats[i]);
    if (data->patient_stats[0] == 0)
    {
        printf("Nenhuma Admission processada\n");
        return;
    }
    
    for(i=0;i < data->max_ads;i++){
        printf("Admission %d processada\n", data->results[i].id);
        if (data->results[i].id > data->results[i+1].id || data->results[i+1].id == 0) 
        {
            return;
        }
    }
    
}

/**
 * Adicionado deallocate_dynamic_memory para log_filename e statistics_filename
*/
void destroy_memory_buffers(struct data_container* data, struct communication* comm) {
    
    size_t buffers_size = data->buffers_size;
    // Shared Memory
    destroy_shared_memory(STR_SHM_MAIN_PATIENT_PTR, comm->main_patient->ptrs, buffers_size * sizeof(struct pointers));
    destroy_shared_memory(STR_SHM_MAIN_PATIENT_BUFFER, comm->main_patient->buffer, buffers_size * sizeof(struct admission));

    destroy_shared_memory(STR_SHM_PATIENT_RECEPT_PTR, comm->patient_receptionist->ptrs, buffers_size * sizeof(int));
    destroy_shared_memory(STR_SHM_PATIENT_RECEPT_BUFFER, comm->patient_receptionist->buffer, buffers_size * sizeof(struct admission));

    destroy_shared_memory(STR_SHM_RECEPT_DOCTOR_PTR, comm->receptionist_doctor->ptrs, buffers_size * sizeof(struct pointers));
    destroy_shared_memory(STR_SHM_RECEPT_DOCTOR_BUFFER, comm->receptionist_doctor->buffer, buffers_size * sizeof(struct admission));

    destroy_shared_memory(STR_SHM_RESULTS, data->results, MAX_RESULTS * sizeof(struct admission));
    destroy_shared_memory(STR_SHM_TERMINATE, data->terminate, sizeof(int));
    // Dynamic Memory
    deallocate_dynamic_memory(data->patient_pids);
    deallocate_dynamic_memory(data->receptionist_pids);
    deallocate_dynamic_memory(data->doctor_pids);

    // Liberta a memoria dinamica reservada para os arrays de estatisticas
    deallocate_dynamic_memory(data->patient_stats);
    deallocate_dynamic_memory(data->receptionist_stats);
    deallocate_dynamic_memory(data->doctor_stats);

    // NEW 
    deallocate_dynamic_memory(data->log_filename);
    deallocate_dynamic_memory(data->statistics_filename);
}

/**
 * Funcao da fase 2
*/
void create_semaphores(struct data_container* data, struct semaphores* sems){

    sems->main_patient->full           = semaphore_create(STR_SEM_MAIN_PATIENT_FULL, 0);
    sems->patient_receptionist->full   = semaphore_create(STR_SEM_PATIENT_RECEPT_FULL, 0);
    sems->receptionist_doctor->full    = semaphore_create(STR_SEM_RECEPT_DOCTOR_FULL, 0);

    sems->main_patient->empty          = semaphore_create(STR_SEM_MAIN_PATIENT_EMPTY, data->buffers_size);
    sems->patient_receptionist->empty  = semaphore_create(STR_SEM_PATIENT_RECEPT_EMPTY, data->buffers_size);
    sems->receptionist_doctor->empty   = semaphore_create(STR_SEM_RECEPT_DOCTOR_EMPTY, data->buffers_size);

    sems->main_patient->mutex          = semaphore_create(STR_SEM_MAIN_PATIENT_MUTEX, 1);
    sems->patient_receptionist->mutex  = semaphore_create(STR_SEM_PATIENT_RECEPT_MUTEX, 1);
    sems->receptionist_doctor->mutex   = semaphore_create(STR_SEM_RECEPT_DOCTOR_MUTEX, 1);

    // Criacao de semaforos para stats apesar de ainda nao implementados
    sems->patient_stats_mutex          = semaphore_create(STR_SEM_PATIENT_STATS_MUTEX, 1);
    sems->receptionist_stats_mutex     = semaphore_create(STR_SEM_RECEPT_STATS_MUTEX, 1);
    sems->doctor_stats_mutex           = semaphore_create(STR_SEM_DOCTOR_STATS_MUTEX, 1);

    sems->results_mutex                = semaphore_create(STR_SEM_RESULTS_MUTEX, 1);

    // Nao tenho a certeza de como implementar o terminate_mutex

}

/**
 * Funcao da fase 2
*/
void wakeup_processes(struct data_container* data, struct semaphores* sems){
    
    size_t i;

    for(i = 0; i < data->n_patients; i++)
        produce_end(sems->main_patient);
    for(i = 0; i < data->n_receptionists; i++)
        produce_end(sems->patient_receptionist);
    for(i = 0; i < data->n_doctors; i++)
        produce_end(sems->receptionist_doctor);
}
/**
 * Funcao da fase 2
*/
void destroy_semaphores(struct semaphores* sems){

    semaphore_destroy(STR_SEM_MAIN_PATIENT_FULL, sems->main_patient->full);
    semaphore_destroy(STR_SEM_PATIENT_RECEPT_FULL, sems->patient_receptionist->full);
    semaphore_destroy(STR_SEM_RECEPT_DOCTOR_FULL, sems->receptionist_doctor->full);

    semaphore_destroy(STR_SEM_MAIN_PATIENT_EMPTY, sems->main_patient->empty);
    semaphore_destroy(STR_SEM_PATIENT_RECEPT_EMPTY, sems->patient_receptionist->empty);
    semaphore_destroy(STR_SEM_RECEPT_DOCTOR_EMPTY, sems->receptionist_doctor->empty);

    semaphore_destroy(STR_SEM_MAIN_PATIENT_MUTEX, sems->main_patient->mutex);
    semaphore_destroy(STR_SEM_PATIENT_RECEPT_MUTEX, sems->patient_receptionist->mutex);
    semaphore_destroy(STR_SEM_RECEPT_DOCTOR_MUTEX, sems->receptionist_doctor->mutex);

    // Mesma sitiacao que o create_semaphores
    semaphore_destroy(STR_SEM_PATIENT_STATS_MUTEX, sems->patient_stats_mutex);
    semaphore_destroy(STR_SEM_RECEPT_STATS_MUTEX, sems->receptionist_stats_mutex);
    semaphore_destroy(STR_SEM_DOCTOR_STATS_MUTEX, sems->doctor_stats_mutex);

    semaphore_destroy(STR_SEM_RESULTS_MUTEX, sems->results_mutex);

    // Mesma sitiacao que o create_semaphores sobre o terminate_mutex

}
/**
 * Autores:
    Rodrigo Marques fc58237
    Chaquil Lewis   fc58812
    Ricardo Braz    fc58184
*/

#include "hospsignal.h"
#include "main.h"
#include "memory.h"
#include "synchronization.h"
#include <stdio.h>
#include <signal.h>
#include <stdlib.h>

// Variáveis globais para acesso na função de tratamento de sinal
struct data_container *global_data;
struct communication *global_comm;
struct semaphores *global_sems;

// Função de tratamento de sinal
void handle_sigint(int sig) {
    if (sig == SIGINT) {
        printf("SIGINT recebido. Encerrando...\n");
        end_execution(global_data, global_comm, global_sems);
        exit(0);
    }
}

// Função para configurar o tratamento de sinal
void setup_signal_handler(struct data_container* data, struct communication* comm, struct semaphores* sems) {
    global_data = data;
    global_comm = comm;
    global_sems = sems;

    // Configurar tratamento de sinal
    if (signal(SIGINT, handle_sigint) == SIG_ERR) {
        perror("Erro ao configurar tratamento de sinal");
        exit(1);
    }
}

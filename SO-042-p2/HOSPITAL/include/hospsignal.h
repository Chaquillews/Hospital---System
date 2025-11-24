/**
 * Autores:
    Rodrigo Marques fc58237
    Chaquil Lewis   fc58812
    Ricardo Braz    fc58184
*/

#include "main.h"
#include "memory.h"
#include "synchronization.h"

/**
 * Função para configurar o tratamento de sinal
*/
void setup_signal_handler(struct data_container* data, 
                          struct communication* comm, 
                          struct semaphores* sems);


/**
 * Função que captura o sinal de interrupção de programa,
 * para liberar todos os recursos do hospital e efetuar 
 * um encerramento normal do programa.
*/
void handle_sigint(int sig);


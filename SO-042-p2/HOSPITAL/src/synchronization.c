/**
 * Autores:
    Rodrigo Marques fc58237
    Chaquil Lewis   fc58812
    Ricardo Braz    fc58184
*/

#include "synchronization.h"
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <stdlib.h>


/* Função que cria um novo semáforo com nome name e valor inicial igual a
* value. Pode concatenar o resultado da função getpid() a name, para tornar
* o nome único para o processo.
*/
sem_t * semaphore_create(char* name, int value){
    // Cria um semaforo com o nome 'name' e o valor 'value'
    sem_t* sem = sem_open(name, O_CREAT, 0xFFFFFFFF, value);
    if (sem == SEM_FAILED) {
        perror("sem_open");
        exit(EXIT_FAILURE);
    }
    
    return sem;
}

/* Função que destroi o semáforo passado em argumento.
*/
void semaphore_destroy(char* name, sem_t* semaphore){
    // Indica que o processo de chamada foi finalizado usando o semaforo indicado por 'semaphore'
    if (sem_close(semaphore) == -1) {
        perror("sem_close");
        exit(EXIT_FAILURE);
    }

    // Remove o semaforo pelo nome 'name'
    if (sem_unlink(name) == -1) {
        perror("sem_unlink");
        exit(EXIT_FAILURE);
    }
}

/* Função que inicia o processo de produzir, fazendo sem_wait nos semáforos
* corretos da estrutura passada em argumento.
*/
void produce_begin(struct prodcons* pc){
    // Bloqueia o semaforo referenciado por 'empty' executando uma operacao de bloqueio de semaforo nesse semaforo
    sem_wait(pc->empty);
    // Bloqueia o semaforo referenciado por 'mutex' executando uma operacao de bloqueio de semaforo nesse semaforo
    sem_wait(pc->mutex);
}

/* Função que termina o processo de produzir, fazendo sem_post nos semáforos
* corretos da estrutura passada em argumento.
*/
void produce_end(struct prodcons* pc){
    // Desbloqueia o semaforo referenciado por 'mutex' executando uma operacao de desbloqueio de semaforo nesse semaforo
    sem_post(pc->mutex);
    // Desbloqueia o semaforo referenciado por 'full' executando uma operacao de desbloqueio de semaforo nesse semaforo
    sem_post(pc->full);
}

/* Função que inicia o processo de consumir, fazendo sem_wait nos semáforos
* corretos da estrutura passada em argumento.
*/
void consume_begin(struct prodcons* pc){
    // Bloqueia o semaforo referenciado por 'full' executando uma operacao de bloqueio de semaforo nesse semaforo
    sem_wait(pc->full);
    // Bloqueia o semaforo referenciado por 'mutex' executando uma operacao de bloqueio de semaforo nesse semaforo
    sem_wait(pc->mutex);
}

/* Função que termina o processo de consumir, fazendo sem_post nos semáforos
* corretos da estrutura passada em argumento.
*/
void consume_end(struct prodcons* pc){
    // Desbloqueia o semaforo referenciado por 'mutex' executando uma operacao de desbloqueio de semaforo nesse semaforo
    sem_post(pc->mutex);
    // Desbloqueia o semaforo referenciado por 'empty' executando uma operacao de desbloqueio de semaforo nesse semaforo
    sem_post(pc->empty);
}

/* Função que faz wait a um semáforo.
*/
void semaphore_lock(sem_t* sem){
    // Bloqueia o semaforo referenciado por 'sem' executando uma operacao de bloqueio de semaforo nesse semaforo
    sem_wait(sem);
}

/* Função que faz post a um semáforo.
*/
void semaphore_unlock(sem_t* sem){
    // Desbloqueia o semaforo referenciado por 'sem' executando uma operacao de desbloqueio de semaforo nesse semaforo
    sem_post(sem);
}
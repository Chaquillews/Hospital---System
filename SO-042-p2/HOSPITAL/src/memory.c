/**
 * Autores:
    Rodrigo Marques fc58237
    Chaquil Lewis   fc58812
    Ricardo Braz    fc58184
*/

#include "memory.h"
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <string.h>
#include <unistd.h>

void* create_shared_memory(char* name, int size) {
    int fd = shm_open(name, O_RDWR | O_CREAT, S_IRUSR | S_IWUSR);
    if(fd == -1){
        perror("shm");
        exit(EXIT_FAILURE); // alteracao de 1 para EXIT_FAILURE
    }
    int ret = ftruncate(fd, size);
    if(ret == -1){
        perror("shm");
        exit(EXIT_FAILURE);// alteracao de 2 para EXIT_FAILURE
    }
    void *ptr = mmap(0, size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if(ptr == MAP_FAILED){
        perror("shm-mmap");
        exit(EXIT_FAILURE);// alteracao de 3 para EXIT_FAILURE
    }
    memset(ptr, 0, size); // nao me lembro porque meti isto aqui na primeira parte
    return ptr;
}

void destroy_shared_memory(char* name, void* ptr, int size) {
    int ret = munmap(ptr, size);
    if(ret == -1){
        perror(name);
        exit(EXIT_FAILURE);// alteracao de 1 para EXIT_FAILURE
    }
    ret = shm_unlink(name);
    if(ret == -1){
        perror(name);
        exit(EXIT_FAILURE);// alteracao de 2 para EXIT_FAILURE
    }
}

void* allocate_dynamic_memory(int size) {
    return calloc(1, size); // Tinha calloc(size, 1) da fase 1
}

void deallocate_dynamic_memory(void* ptr) {
    free(ptr);
}

void write_main_patient_buffer(struct circular_buffer* buffer, int buffer_size, struct admission* ad) {
    size_t i = buffer->ptrs->in;
    if(((i + 1) % buffer_size) != buffer->ptrs->out){
        (buffer->buffer)[i] = *ad;
        buffer->ptrs->in = (i + 1) % buffer_size;
    }
}

void write_patient_receptionist_buffer(struct rnd_access_buffer* buffer, int buffer_size, struct admission* ad) {
    for(size_t i=0;i < buffer_size;i++){
        if((buffer->ptrs)[i] == 0){
            (buffer->buffer)[i] = *ad;
            (buffer->ptrs)[i] = 1;
            break;
        }
    }
}

void write_receptionist_doctor_buffer(struct circular_buffer* buffer, int buffer_size, struct admission* ad) {
    size_t i = buffer->ptrs->in;
    if(((i + 1) % buffer_size) != buffer->ptrs->out){
        (buffer->buffer)[i] = *ad;
        buffer->ptrs->in = (i + 1) % buffer_size;
    }
}

void read_main_patient_buffer(struct circular_buffer* buffer, int patient_id, int buffer_size, struct admission* ad) {
    size_t o = buffer->ptrs->out;
    ad->id = -1;

    // Check if the buffer is not empty and the element at index 'o' matches the patient_id
    if (buffer->ptrs->in != o && (buffer->buffer)[o].requesting_patient == patient_id) {
        *ad = (buffer->buffer)[o];
        buffer->ptrs->out = (o + 1) % buffer_size;
    }
}

void read_patient_receptionist_buffer(struct rnd_access_buffer* buffer, int buffer_size, struct admission* ad) {
    size_t i;

    for (i = 0; i < buffer_size; i++) {
        if ((buffer->ptrs)[i] == 1) {
            *ad = (buffer->buffer)[i];
            (buffer->ptrs)[i] = 0; // Marca a posicao como vazia
            return;
        }
    }

    // Se nenhum elemento foi encontrado
    ad->id = -1;
}

void read_receptionist_doctor_buffer(struct circular_buffer* buffer, int doctor_id, int buffer_size, struct admission* ad) {
    size_t o = buffer->ptrs->out;
    ad->id = -1;

    // Check if the buffer is not empty and the element at index 'o' matches the patient_id
    if (buffer->ptrs->in != o && (buffer->buffer)[o].requested_doctor == doctor_id) {
        *ad = (buffer->buffer)[o];
        buffer->ptrs->out = (o + 1) % buffer_size;
    }
}
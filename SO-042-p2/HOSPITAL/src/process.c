/**
 * Autores:
    Rodrigo Marques fc58237
    Chaquil Lewis   fc58812
    Ricardo Braz    fc58184
*/

#include "process.h"
#include "patient.h"
#include "doctor.h"
#include "receptionist.h"
#include "memory.h"
#include <stdlib.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

int launch_patient(int patient_id, struct data_container* data, struct communication* comm, struct semaphores* sems){
    pid_t pid = fork();

    if (pid < 0){
        //Erro ao criar o processo Paciente 
        exit(1);
    } else if(pid == 0){
        int processo_filho = execute_patient(patient_id, data, comm, sems);
        exit(processo_filho);
    }
    
    return pid;
}

int launch_receptionist(int receptionist_id, struct data_container* data, struct communication* comm, struct semaphores* sems){
    pid_t pid = fork();

    if (pid < 0){
        //Erro ao criar o processo receptionista
        exit(1);
    } else if(pid == 0){
        int processo_filho = execute_receptionist(receptionist_id, data, comm, sems);
        exit(processo_filho);
    }
    
    return pid;
}

int launch_doctor(int doctor_id, struct data_container* data, struct communication* comm, struct semaphores* sems){
    pid_t pid = fork();

    if (pid < 0){
        //Erro ao criar o processo Doctor
        exit(1);
    } else if (pid == 0){
        int processo_filho = execute_doctor(doctor_id, data, comm, sems);
        exit(processo_filho);
    }
    
    return pid;
}

int wait_process(int process_id){
    int status;
    waitpid(process_id, &status, 0);
    if (WIFEXITED(status)){
        return WEXITSTATUS(status);
    } else{
        return -1;
    }
    
}
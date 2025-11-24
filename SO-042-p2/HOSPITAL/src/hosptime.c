/**
 * Autores:
    Rodrigo Marques fc58237
    Chaquil Lewis   fc58812
    Ricardo Braz    fc58184
*/

#include "hosptime.h"
#include <time.h>
#include <stdio.h>
#include <stdlib.h>

void start_admission(struct admission *ad){
                        // ou 0
    if((clock_gettime(CLOCK_REALTIME, &(ad->create_time))) < 0){
        perror("clock_gettime");
        exit(-1);
    }
}

void patient_received(struct admission *ad){
                        // ou 0
    if((clock_gettime(CLOCK_REALTIME, &(ad->patient_time))) < 0){
        perror("clock_gettime");
        exit(-1);
    }
}

void receptionist_received(struct admission *ad){
                        // ou 0
    if((clock_gettime(CLOCK_REALTIME, &(ad->receptionist_time))) < 0){
        perror("clock_gettime");
        exit(-1);
    }
}

void doctor_received(struct admission *ad){
                        // ou 0
    if((clock_gettime(CLOCK_REALTIME, &(ad->doctor_time))) < 0){
        perror("clock_gettime");
        exit(-1);
    }
}
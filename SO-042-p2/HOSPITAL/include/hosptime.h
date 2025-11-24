/**
 * Autores:
    Rodrigo Marques fc58237
    Chaquil Lewis   fc58812
    Ricardo Braz    fc58184
*/

#include "memory.h"

/* Funcao que preenche o create_time (memory.h)
* da admissao com o tempo atual do sistema
*/
void start_admission(struct admission *ad);

/* Funcao que preenche o patient_time (memory.h)
* da admissao com o tempo atual do sistema
*/
void patient_received(struct admission *ad);

/* Funcao que preenche o receptionist_time (memory.h)
* da admissao com o tempo atual do sistema
*/
void receptionist_received(struct admission *ad);

/* Funcao que preenche o doctor_time (memory.h)
* da admissao com o tempo atual do sistema
*/
void doctor_received(struct admission *ad);

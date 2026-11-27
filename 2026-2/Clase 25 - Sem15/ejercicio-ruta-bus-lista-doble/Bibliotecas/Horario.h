#ifndef RUTABUSLISTADOBLE_HORARIO_H
#define RUTABUSLISTADOBLE_HORARIO_H
#include "Hora.h"

struct Horario {
    struct Hora ida;        // llegada en el sentido cabeza -> cola
    struct Hora vuelta;     // llegada en el sentido cola -> cabeza
};

#endif //RUTABUSLISTADOBLE_HORARIO_H

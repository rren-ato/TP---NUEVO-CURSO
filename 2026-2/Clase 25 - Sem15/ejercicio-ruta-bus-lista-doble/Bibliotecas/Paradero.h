#ifndef RUTABUSLISTADOBLE_PARADERO_H
#define RUTABUSLISTADOBLE_PARADERO_H
#include "Ubicacion.h"
#include "Horario.h"

struct Paradero {
    char* codigo;
    char* nombre;                   // nullptr hasta que se lea paraderos.csv
    struct Ubicacion ubicacion;
    int minutosParada;
    struct Horario horario;         // Paradero -> Horario -> Hora
    bool tieneDatos;                // true cuando aparece en paraderos.csv
};

#endif //RUTABUSLISTADOBLE_PARADERO_H

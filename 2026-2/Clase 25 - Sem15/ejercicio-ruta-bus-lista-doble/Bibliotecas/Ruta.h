#ifndef RUTABUSLISTADOBLE_RUTA_H
#define RUTABUSLISTADOBLE_RUTA_H
#include "Hora.h"
#include "Contador.h"

// Datos de la ruta; los paraderos van en la lista doble.
// Se inicializa con inicializarRuta usando las constantes de FuncionesAuxiliares.h.
struct Ruta {
    struct Hora salida;
    double velocidad;               // km/h
    int minutosDescanso;            // en el terminal antes de la vuelta
    int cantidad;                   // paraderos en la ruta
    double distancia;               // km de un sentido
    struct Contador cambios;
};

#endif //RUTABUSLISTADOBLE_RUTA_H

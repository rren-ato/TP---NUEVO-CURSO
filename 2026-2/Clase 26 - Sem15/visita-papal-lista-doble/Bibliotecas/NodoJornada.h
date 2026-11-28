#ifndef VISITAPAPALLISTADOBLE_NODOJORNADA_H
#define VISITAPAPALLISTADOBLE_NODOJORNADA_H
#include "Jornada.h"

struct NodoJornada {
    struct Jornada jornada;
    struct NodoJornada* anterior;
    struct NodoJornada* siguiente;
};

#endif //VISITAPAPALLISTADOBLE_NODOJORNADA_H

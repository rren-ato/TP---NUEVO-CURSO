#ifndef RUTABUSLISTADOBLE_NODODOBLE_H
#define RUTABUSLISTADOBLE_NODODOBLE_H
#include "Paradero.h"

struct NodoDoble {
    struct Paradero paradero;       // información
    struct NodoDoble* anterior;     // nodo previo
    struct NodoDoble* siguiente;    // próximo nodo
};

#endif //RUTABUSLISTADOBLE_NODODOBLE_H

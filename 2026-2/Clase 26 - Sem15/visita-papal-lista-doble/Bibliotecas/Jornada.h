#ifndef VISITAPAPALLISTADOBLE_JORNADA_H
#define VISITAPAPALLISTADOBLE_JORNADA_H
#include "Acto.h"

#define MAX_ACTOS 10

struct Jornada {
    int dia;
    char* ciudad;
    int inicio;
    int limite;
    int fin;
    struct Acto actos[MAX_ACTOS];
    int cantidad;
};

#endif //VISITAPAPALLISTADOBLE_JORNADA_H

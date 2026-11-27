#ifndef RUTABUSLISTADOBLE_UBICACION_H
#define RUTABUSLISTADOBLE_UBICACION_H

struct Ubicacion {
    char* distrito;         // nullptr hasta que se lea paraderos.csv
    double kilometro;       // posición del paradero sobre el corredor
};

#endif //RUTABUSLISTADOBLE_UBICACION_H

#ifndef RUTABUSLISTADOBLE_CAMBIO_H
#define RUTABUSLISTADOBLE_CAMBIO_H

#define CERRAR "CERRAR"
#define AGREGAR_DESPUES "AGREGAR_DESPUES"
#define AGREGAR_ANTES "AGREGAR_ANTES"

// Una línea de cambios.csv
struct Cambio {
    char* tipo;
    char* codigo;
    char* referencia;
    int minutosParada;
};

#endif //RUTABUSLISTADOBLE_CAMBIO_H

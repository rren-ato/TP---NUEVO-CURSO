#ifndef RUTABUSLISTADOBLE_CONTADOR_H
#define RUTABUSLISTADOBLE_CONTADOR_H

// Contadores de lo que ocurre durante el proceso
struct Contador {
    int aplicados;          // cambios realizados
    int ignorados;          // cambios con paraderos inexistentes o repetidos
    int sinDatos;           // paraderos eliminados por no estar en paraderos.csv
};

#endif //RUTABUSLISTADOBLE_CONTADOR_H

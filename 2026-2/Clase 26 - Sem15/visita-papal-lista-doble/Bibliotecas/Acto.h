#ifndef VISITAPAPALLISTADOBLE_ACTO_H
#define VISITAPAPALLISTADOBLE_ACTO_H

#define FIJO 'F'
#define OPCIONAL 'O'
#define IMPREVISTO 'I'

struct Acto {
    char* codigo;
    char* nombre;
    int traslado;
    int duracion;
    char tipo;
    int inicio;
    int fin;
};

#endif //VISITAPAPALLISTADOBLE_ACTO_H

#include "Bibliotecas/FuncionesAuxiliares.h"

int main() {
    struct NodoJornada* jornadas = nullptr;

    cargarJornadas("ArchivosDeDatos/jornadas.csv", jornadas);
    cargarActos("ArchivosDeDatos/itinerario.csv", jornadas);
    calcularHorarios(jornadas);
    recortarJornadas(jornadas);
    calcularHorarios(jornadas);
    emitirReportesPorCiudad(jornadas);
    liberarItinerario(jornadas);
    return 0;
}

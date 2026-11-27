#include "Bibliotecas/NodoDoble.h"
#include "Bibliotecas/FuncionesAuxiliares.h"

using namespace std;

int main() {
    struct NodoDoble* lista;
    struct Ruta ruta;
    inicializarRuta(ruta);
    crearLista("ArchivosDeDatos/ruta.csv", lista);
    aplicarCambios("ArchivosDeDatos/cambios.csv", lista, ruta);
    completarParaderos("ArchivosDeDatos/paraderos.csv", lista);
    eliminarSinDatos(lista, ruta);
    calcularHorarios(lista, ruta);
    mostrarLista("ArchivosDeReportes/itinerario.txt", "Corredor Rojo 201", lista, ruta);
    eliminarLista(lista);
    return 0;
}

#ifndef RUTABUSLISTADOBLE_FUNCIONESAUXILIARES_H
#define RUTABUSLISTADOBLE_FUNCIONESAUXILIARES_H

#include <cstring>
#include <iostream>
#include <fstream>
#include <iomanip>

#include "NodoDoble.h"
#include "Ruta.h"
#include "Cambio.h"

using namespace std;

#define TAM_LINEA 100
#define TAM_CODIGO 10
#define ANCHO_REPORTE 84

// Datos de la ruta
#define HORA_SALIDA 6
#define MINUTO_SALIDA 0
#define VELOCIDAD_PROMEDIO 22.0     // km/h
#define MINUTOS_DESCANSO 15         // en el terminal antes de la vuelta

// Creación de la lista
void inicializarRuta(struct Ruta& ruta);
void crearLista(const char* nombArch, struct NodoDoble*& lista);
void inicializarParadero(struct Paradero& paradero, const char* codigo, int minutosParada);
void insertarAlFinal(struct NodoDoble*& lista, const struct Paradero& paradero);
void insertarDespues(struct NodoDoble* p, const struct Paradero& paradero);
void insertarAntes(struct NodoDoble*& lista, struct NodoDoble* p,
                   const struct Paradero& paradero);
struct NodoDoble* buscar(const char* codigo, struct NodoDoble* lista);
struct NodoDoble* buscarUltimo(struct NodoDoble* lista);
char* leerCadenaExacta(ifstream& arch, char delimitador);

// Cambios de la semana
void aplicarCambios(const char* nombArch, struct NodoDoble*& lista, struct Ruta& ruta);
void leerDatosCambio(ifstream& arch, struct Cambio& cambio);
void liberarCambio(struct Cambio& cambio);
bool aplicarCambio(struct NodoDoble*& lista, const struct Cambio& cambio);
bool agregarParadero(struct NodoDoble*& lista, struct NodoDoble* p,
                     const struct Cambio& cambio);

// Eliminación de nodos
bool eliminarDeLaLista(const char* codigo, struct NodoDoble*& lista);
void eliminarSinDatos(struct NodoDoble*& lista, struct Ruta& ruta);

// Datos de los paraderos
void completarParaderos(const char* nombArch, struct NodoDoble* lista);
void leerDatosParadero(ifstream& arch, struct Paradero& paradero);

// Horarios
void calcularHorarios(struct NodoDoble* lista, struct Ruta& ruta);
int calcularIda(struct NodoDoble* lista, struct Ruta& ruta);
void calcularVuelta(struct NodoDoble* lista, const struct Ruta& ruta, int minutos);
int tiempoDeTramo(const struct Ruta& ruta, const struct Paradero& desde,
                  const struct Paradero& hasta, bool desdeEsInicio);
int minutosDeViaje(const struct Ruta& ruta, const struct Paradero& desde,
                   const struct Paradero& hasta);
double distanciaEntre(const struct Paradero& desde, const struct Paradero& hasta);
int aMinutos(const struct Hora& hora);
struct Hora aHora(int minutos);

// Reportes
void mostrarLista(const char* nombArch, const char* titulo, struct NodoDoble* lista,
                  const struct Ruta& ruta);
void imprimeTitulo(ofstream& arch, const char* titulo, const struct Ruta& ruta);
void imprimeEncabezado(ofstream& arch, const char* sentido);
void imprimeEnOrden(ofstream& arch, struct NodoDoble* lista);
void imprimeEnOrdenInverso(ofstream& arch, struct NodoDoble* lista);
void imprimeParadero(ofstream& arch, int orden, const struct Paradero& paradero,
                     const struct Hora& llegada);
void imprimeResumen(ofstream& arch, struct NodoDoble* lista, const struct Ruta& ruta);
void imprimeHora(ofstream& arch, const struct Hora& hora);
void imprimeLinea(ofstream& arch, char car, int n);

// Liberación de memoria
void liberarParadero(struct Paradero& paradero);
void eliminarLista(struct NodoDoble*& lista);

#endif //RUTABUSLISTADOBLE_FUNCIONESAUXILIARES_H

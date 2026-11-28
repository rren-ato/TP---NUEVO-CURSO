#ifndef VISITAPAPALLISTADOBLE_FUNCIONESAUXILIARES_H
#define VISITAPAPALLISTADOBLE_FUNCIONESAUXILIARES_H

#include <cstring>
#include <iostream>
#include <fstream>
#include <iomanip>

#include "NodoJornada.h"

using namespace std;

#define TAM_LINEA 100
#define PREFIJO_REPORTE "ArchivosDeReportes/Reporte_"
#define EXTENSION_REPORTE ".txt"

void cargarJornadas(const char* nombArch, struct NodoJornada*& jornadas);
void cargarActos(const char* nombArch, struct NodoJornada* jornadas);
int leerHora(ifstream& arch);
char* leerCadenaExacta(ifstream& arch, char delimitador);

void insertarJornadaAlFinal(struct NodoJornada*& lista, const struct Jornada& jornada);
struct NodoJornada* buscarJornada(struct NodoJornada* lista, int dia);

void insertarActo(struct Jornada& jornada, int pos, const struct Acto& acto);
void quitarActo(struct Jornada& jornada, int pos);
void liberarActo(struct Acto& acto);

void calcularHorarios(struct NodoJornada* jornadas);
void calcularHorariosJornada(struct Jornada& jornada);

void recortarJornadas(struct NodoJornada* jornadas);
void recortarJornada(struct Jornada& jornada);
int buscarCandidato(const struct Jornada& jornada);

void emitirReportesPorCiudad(struct NodoJornada* jornadas);
bool esPrimeraDeSuCiudad(struct NodoJornada* nj);
void emitirReporteCiudad(const char* nombArch, struct NodoJornada* jornadas,
                         const char* ciudad);
void imprimeJornada(ofstream& arch, const struct Jornada& jornada);
void imprimeActo(ofstream& arch, const struct Acto& acto);
void imprimeHora(ofstream& arch, int minutos, int ancho);

void liberarItinerario(struct NodoJornada*& jornadas);
void liberarActos(struct Jornada& jornada);

#endif //VISITAPAPALLISTADOBLE_FUNCIONESAUXILIARES_H

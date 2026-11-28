#include "FuncionesAuxiliares.h"

void cargarJornadas(const char* nombArch, struct NodoJornada*& jornadas) {
    ifstream arch(nombArch, ios::in);
    if (not arch.is_open()) {
        cout << "ERROR: No se pudo abrir el archivo " << nombArch << endl;
        exit(1);
    }
    struct Jornada jornada {};
    char c;
    while (true) {
        arch >> jornada.dia >> c;
        if (arch.eof()) {
            break;
        }
        jornada.ciudad = leerCadenaExacta(arch, ',');
        jornada.inicio = leerHora(arch);
        arch >> c;
        jornada.limite = leerHora(arch);
        jornada.cantidad = 0;
        insertarJornadaAlFinal(jornadas, jornada);
    }
}

void cargarActos(const char* nombArch, struct NodoJornada* jornadas) {
    ifstream arch(nombArch, ios::in);
    if (not arch.is_open()) {
        cout << "ERROR: No se pudo abrir el archivo " << nombArch << endl;
        exit(1);
    }
    struct Acto acto {};
    struct NodoJornada* nj;
    int dia;
    char c;
    while (true) {
        acto.codigo = leerCadenaExacta(arch, ',');
        if (arch.eof()) {
            delete[] acto.codigo;
            break;
        }
        arch >> dia >> c;
        acto.nombre = leerCadenaExacta(arch, ',');
        arch >> acto.traslado >> c >> acto.duracion >> c >> acto.tipo;
        arch.get();
        nj = buscarJornada(jornadas, dia);
        insertarActo(nj->jornada, nj->jornada.cantidad, acto);
    }
}

int leerHora(ifstream& arch) {
    int hh;
    int mm;
    char c;
    arch >> hh >> c >> mm;
    return hh * 60 + mm;
}

char* leerCadenaExacta(ifstream& arch, char delimitador) {
    char buffer[TAM_LINEA];
    char* cadena;
    arch.getline(buffer, TAM_LINEA, delimitador);
    cadena = new char[strlen(buffer) + 1];
    strcpy(cadena, buffer);
    return cadena;
}

void insertarJornadaAlFinal(struct NodoJornada*& lista, const struct Jornada& jornada) {
    struct NodoJornada* p = lista;
    struct NodoJornada* nuevo;
    nuevo = new struct NodoJornada;
    nuevo->jornada = jornada;
    nuevo->siguiente = nullptr;
    if (not lista) {
        nuevo->anterior = nullptr;
        lista = nuevo;
    } else {
        while (p->siguiente) {
            p = p->siguiente;
        }
        nuevo->anterior = p;
        p->siguiente = nuevo;
    }
}

struct NodoJornada* buscarJornada(struct NodoJornada* lista, int dia) {
    struct NodoJornada* p = lista;
    while (p and p->jornada.dia != dia) {
        p = p->siguiente;
    }
    return p;
}

void insertarActo(struct Jornada& jornada, int pos, const struct Acto& acto) {
    if (jornada.cantidad == MAX_ACTOS) {
        cout << "ERROR: La jornada " << jornada.dia << " esta llena" << endl;
        exit(1);
    }
    for (int i = jornada.cantidad; i > pos; i--) {
        jornada.actos[i] = jornada.actos[i - 1];
    }
    jornada.actos[pos] = acto;
    jornada.cantidad++;
}

void quitarActo(struct Jornada& jornada, int pos) {
    for (int i = pos; i < jornada.cantidad - 1; i++) {
        jornada.actos[i] = jornada.actos[i + 1];
    }
    jornada.cantidad--;
}

void liberarActo(struct Acto& acto) {
    delete[] acto.codigo;
    delete[] acto.nombre;
}

void calcularHorarios(struct NodoJornada* jornadas) {
    struct NodoJornada* nj = jornadas;
    while (nj) {
        calcularHorariosJornada(nj->jornada);
        nj = nj->siguiente;
    }
}

void calcularHorariosJornada(struct Jornada& jornada) {
    int hora = jornada.inicio;
    for (int i = 0; i < jornada.cantidad; i++) {
        jornada.actos[i].inicio = hora + jornada.actos[i].traslado;
        jornada.actos[i].fin = jornada.actos[i].inicio + jornada.actos[i].duracion;
        hora = jornada.actos[i].fin;
    }
    jornada.fin = hora;
}

void recortarJornadas(struct NodoJornada* jornadas) {
    struct NodoJornada* nj = jornadas;
    while (nj) {
        recortarJornada(nj->jornada);
        nj = nj->siguiente;
    }
}

void recortarJornada(struct Jornada& jornada) {
    int pos = buscarCandidato(jornada);
    while (jornada.fin > jornada.limite and pos != -1) {
        jornada.fin -= jornada.actos[pos].traslado + jornada.actos[pos].duracion;
        liberarActo(jornada.actos[pos]);
        quitarActo(jornada, pos);
        pos = buscarCandidato(jornada);
    }
}

int buscarCandidato(const struct Jornada& jornada) {
    for (int i = jornada.cantidad - 1; i >= 0; i--) {
        if (jornada.actos[i].tipo == OPCIONAL) {
            return i;
        }
    }
    return -1;
}

void emitirReportesPorCiudad(struct NodoJornada* jornadas) {
    struct NodoJornada* nj = jornadas;
    char nombArch[TAM_LINEA];
    while (nj) {
        if (esPrimeraDeSuCiudad(nj)) {
            strcpy(nombArch, PREFIJO_REPORTE);
            strcat(nombArch, nj->jornada.ciudad);
            strcat(nombArch, EXTENSION_REPORTE);
            emitirReporteCiudad(nombArch, jornadas, nj->jornada.ciudad);
        }
        nj = nj->siguiente;
    }
}

bool esPrimeraDeSuCiudad(struct NodoJornada* nj) {
    struct NodoJornada* p = nj->anterior;
    while (p and strcmp(p->jornada.ciudad, nj->jornada.ciudad) != 0) {
        p = p->anterior;
    }
    return p == nullptr;
}

void emitirReporteCiudad(const char* nombArch, struct NodoJornada* jornadas, const char* ciudad) {
    ofstream arch(nombArch, ios::out);
    if (not arch.is_open()) {
        cout << "ERROR: No se pudo abrir el archivo " << nombArch << endl;
        exit(1);
    }
    struct NodoJornada* nj = jornadas;
    int actos = 0;
    int cantJornadas = 0;
    int dentro = 0;
    arch << "VISITA DEL PAPA LEON XIV AL PERU - ITINERARIO EN " << ciudad << endl << endl;
    while (nj) {
        if (strcmp(nj->jornada.ciudad, ciudad) == 0) {
            imprimeJornada(arch, nj->jornada);
            actos += nj->jornada.cantidad;
            cantJornadas++;
            if (nj->jornada.fin <= nj->jornada.limite) {
                dentro++;
            }
        }
        nj = nj->siguiente;
    }
    arch << left << setw(29) << "Jornadas en la ciudad:" << cantJornadas << endl;
    arch << left << setw(29) << "Actos en la ciudad:" << actos << endl;
    arch << left << setw(29) << "Jornadas dentro del limite:" << dentro
         << right << setw(3) << "de" << setw(2) << cantJornadas << endl;
}

void imprimeJornada(ofstream& arch, const struct Jornada& jornada) {
    int exceso = jornada.fin - jornada.limite;
    arch << left << setw(4) << "DIA" << setw(3) << jornada.dia << "Inicio:";
    imprimeHora(arch, jornada.inicio, 6);
    arch << right << setw(9) << "Limite:";
    imprimeHora(arch, jornada.limite, 6);
    arch << right << setw(6) << "Fin:";
    imprimeHora(arch, jornada.fin, 6);
    if (exceso > 0) {
        arch << right << setw(25) << "<< EXCEDE EL LIMITE EN" << setw(3) << exceso << setw(4) << "min";
    }
    arch << endl;
    for (int i = 0; i < jornada.cantidad; i++) {
        imprimeActo(arch, jornada.actos[i]);
    }
    arch << endl;
}

void imprimeActo(ofstream& arch, const struct Acto& acto) {
    arch << left << setw(5) << acto.codigo << setw(30) << acto.nombre;
    imprimeHora(arch, acto.inicio, 6);
    imprimeHora(arch, acto.fin, 6);
    arch << right << setw(3) << acto.tipo << endl;
}

void imprimeHora(ofstream& arch, int minutos, int ancho) {
    int hh = minutos / 60;
    int mm = minutos % 60;
    arch << right << setw(ancho - 4) << hh / 10 << hh % 10 << ':' << mm / 10 << mm % 10;
}

void liberarItinerario(struct NodoJornada*& jornadas) {
    struct NodoJornada* sale;
    while (jornadas) {
        sale = jornadas;
        jornadas = jornadas->siguiente;
        liberarActos(sale->jornada);
        delete[] sale->jornada.ciudad;
        delete sale;
    }
}

void liberarActos(struct Jornada& jornada) {
    for (int i = 0; i < jornada.cantidad; i++) {
        liberarActo(jornada.actos[i]);
    }
}

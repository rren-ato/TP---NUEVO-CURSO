#include "FuncionesAuxiliares.h"

// Los datos de la ruta vienen de las constantes; los totales y contadores
// empiezan en 0 y se llenan durante el proceso.
void inicializarRuta(struct Ruta& ruta) {
    ruta.salida.hora = HORA_SALIDA;
    ruta.salida.minuto = MINUTO_SALIDA;
    ruta.velocidad = VELOCIDAD_PROMEDIO;
    ruta.minutosDescanso = MINUTOS_DESCANSO;
    ruta.cantidad = 0;
    ruta.distancia = 0;
    ruta.cambios.aplicados = 0;
    ruta.cambios.ignorados = 0;
    ruta.cambios.sinDatos = 0;
}

// Formato: codigo,minutosParada. Cada paradero se agrega al final:
// se respeta el orden del archivo.
void crearLista(const char* nombArch, struct NodoDoble*& lista) {
    ifstream arch(nombArch, ios::in);
    if (not arch.is_open()) {
        cout << "ERROR: No se pudo abrir el archivo "
                << nombArch << endl;
        exit(1);
    }
    struct Paradero paradero {};
    char codigo[TAM_CODIGO];
    int minutosParada;
    lista = nullptr;
    while (true) {
        arch.getline(codigo, TAM_CODIGO, ',');
        if (arch.eof()) {
            break;
        }
        arch >> minutosParada;
        arch.get();
        inicializarParadero(paradero, codigo, minutosParada);
        insertarAlFinal(lista, paradero);
    }
}

// Los datos que llegan en paraderos.csv quedan vacíos por ahora.
void inicializarParadero(struct Paradero& paradero, const char* codigo, int minutosParada) {
    paradero.codigo = new char[strlen(codigo) + 1];
    strcpy(paradero.codigo, codigo);
    paradero.nombre = nullptr;
    paradero.ubicacion.distrito = nullptr;
    paradero.ubicacion.kilometro = 0;
    paradero.minutosParada = minutosParada;
    paradero.horario.ida = aHora(0);
    paradero.horario.vuelta = aHora(0);
    paradero.tieneDatos = false;
}

// Hay que recorrer la lista hasta llegar al último nodo.
void insertarAlFinal(struct NodoDoble*& lista, const struct Paradero& paradero) {
    struct NodoDoble* p = lista;
    struct NodoDoble* nuevo;
    nuevo = new struct NodoDoble;
    nuevo->paradero = paradero;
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

// Inserta después de p sin recorrer: nunca cambia el inicio de la lista.
// Primero se usa p->siguiente para llegar al vecino y al final se reemplaza.
void insertarDespues(struct NodoDoble* p, const struct Paradero& paradero) {
    struct NodoDoble* nuevo;
    nuevo = new struct NodoDoble;
    nuevo->paradero = paradero;
    nuevo->anterior = p;
    nuevo->siguiente = p->siguiente;
    if (p->siguiente) {
        p->siguiente->anterior = nuevo;
    }
    p->siguiente = nuevo;
}

// Inserta antes de p sin recorrer: p conoce a su anterior.
// Si p era el primero, el nuevo pasa a ser el inicio de la lista.
void insertarAntes(struct NodoDoble*& lista, struct NodoDoble* p,
                   const struct Paradero& paradero) {
    struct NodoDoble* nuevo;
    nuevo = new struct NodoDoble;
    nuevo->paradero = paradero;
    nuevo->siguiente = p;
    nuevo->anterior = p->anterior;
    if (not p->anterior) {
        lista = nuevo;
    } else {
        p->anterior->siguiente = nuevo;
    }
    p->anterior = nuevo;
}

// Devuelve la dirección del nodo encontrado, o nullptr.
struct NodoDoble* buscar(const char* codigo, struct NodoDoble* lista) {
    struct NodoDoble* p = lista;
    while (p and strcmp(p->paradero.codigo, codigo) != 0) {
        p = p->siguiente;
    }
    return p;
}

// Devuelve el último nodo (donde empieza la vuelta), o nullptr si está vacía.
struct NodoDoble* buscarUltimo(struct NodoDoble* lista) {
    struct NodoDoble* p = lista;
    if (p) {
        while (p->siguiente) {
            p = p->siguiente;
        }
    }
    return p;
}

char* leerCadenaExacta(ifstream& arch, char delimitador) {
    char cadena[TAM_LINEA];
    char* cad;
    arch.getline(cadena, TAM_LINEA, delimitador);
    cad = new char[strlen(cadena) + 1];
    strcpy(cad, cadena);
    return cad;
}

// Los cambios se aplican en el orden del archivo. Cada cambio se libera
// después de aplicarlo: el paradero agregado guarda su propia copia del código.
void aplicarCambios(const char* nombArch, struct NodoDoble*& lista, struct Ruta& ruta) {
    ifstream arch(nombArch, ios::in);
    if (not arch.is_open()) {
        cout << "ERROR: No se pudo abrir el archivo "
                << nombArch << endl;
        exit(1);
    }
    struct Cambio cambio {};
    while (true) {
        cambio.tipo = leerCadenaExacta(arch, ',');
        if (arch.eof()) {
            delete[] cambio.tipo;
            break;
        }
        leerDatosCambio(arch, cambio);
        if (aplicarCambio(lista, cambio)) {
            ruta.cambios.aplicados++;
        } else {
            ruta.cambios.ignorados++;
        }
        liberarCambio(cambio);
    }
}

// Lee lo que sigue al tipo:
// CERRAR,codigo   |   AGREGAR_DESPUES/AGREGAR_ANTES,codigo,referencia,minutos
void leerDatosCambio(ifstream& arch, struct Cambio& cambio) {
    if (strcmp(cambio.tipo, CERRAR) == 0) {
        cambio.codigo = leerCadenaExacta(arch, '\n');
        cambio.referencia = nullptr;
        cambio.minutosParada = 0;
    } else {
        cambio.codigo = leerCadenaExacta(arch, ',');
        cambio.referencia = leerCadenaExacta(arch, ',');
        arch >> cambio.minutosParada;
        arch.get();
    }
}

// delete[] sobre nullptr no hace nada, por eso no se valida la referencia.
void liberarCambio(struct Cambio& cambio) {
    delete[] cambio.tipo;
    delete[] cambio.codigo;
    delete[] cambio.referencia;
}

// Se ignora si el paradero a cerrar o el de referencia no existe,
// o si el paradero a agregar ya está en la ruta.
bool aplicarCambio(struct NodoDoble*& lista, const struct Cambio& cambio) {
    struct NodoDoble* p;
    if (strcmp(cambio.tipo, CERRAR) == 0) {
        return eliminarDeLaLista(cambio.codigo, lista);
    }
    p = buscar(cambio.referencia, lista);
    if (not p or buscar(cambio.codigo, lista)) {
        return false;
    }
    return agregarParadero(lista, p, cambio);
}

// p es el paradero de referencia.
bool agregarParadero(struct NodoDoble*& lista, struct NodoDoble* p,
                     const struct Cambio& cambio) {
    struct Paradero paradero {};
    if (strcmp(cambio.tipo, AGREGAR_DESPUES) == 0) {
        inicializarParadero(paradero, cambio.codigo, cambio.minutosParada);
        insertarDespues(p, paradero);
        return true;
    }
    if (strcmp(cambio.tipo, AGREGAR_ANTES) == 0) {
        inicializarParadero(paradero, cambio.codigo, cambio.minutosParada);
        insertarAntes(lista, p, paradero);
        return true;
    }
    return false;
}

// No hace falta ant: el nodo encontrado conoce a su anterior.
bool eliminarDeLaLista(const char* codigo, struct NodoDoble*& lista) {
    struct NodoDoble* p = buscar(codigo, lista);
    if (not p) {
        return false;
    }
    if (not p->anterior) {
        lista = p->siguiente;
    } else {
        p->anterior->siguiente = p->siguiente;
    }
    if (p->siguiente) {
        p->siguiente->anterior = p->anterior;
    }
    liberarParadero(p->paradero);
    delete p;
    return true;
}

// Elimina todos los paraderos que no aparecieron en paraderos.csv.
void eliminarSinDatos(struct NodoDoble*& lista, struct Ruta& ruta) {
    struct NodoDoble* p = lista;
    struct NodoDoble* sale;
    while (p) {
        if (p->paradero.tieneDatos) {
            p = p->siguiente;
        } else {
            sale = p;
            if (not p->anterior) {
                lista = p->siguiente;
            } else {
                p->anterior->siguiente = p->siguiente;
            }
            if (p->siguiente) {
                p->siguiente->anterior = p->anterior;
            }
            p = p->siguiente;
            liberarParadero(sale->paradero);
            delete sale;
            ruta.cambios.sinDatos++;
        }
    }
}

// Formato: codigo,nombre,distrito,kilometro
void completarParaderos(const char* nombArch, struct NodoDoble* lista) {
    ifstream arch(nombArch, ios::in);
    if (not arch.is_open()) {
        cout << "ERROR: No se pudo abrir el archivo "
                << nombArch << endl;
        exit(1);
    }
    struct NodoDoble* p;
    char codigo[TAM_CODIGO];
    while (true) {
        arch.getline(codigo, TAM_CODIGO, ',');
        if (arch.eof()) {
            break;
        }
        p = buscar(codigo, lista);
        if (p) {
            leerDatosParadero(arch, p->paradero);
        } else {
            // paradero que no está en la ruta: se salta la línea
            while (arch.get() != '\n' and not arch.eof()) {
            }
        }
    }
}

// Lee lo que sigue al código: nombre, distrito y kilómetro.
// Si el paradero ya tenía datos (línea repetida), se liberan los anteriores.
void leerDatosParadero(ifstream& arch, struct Paradero& paradero) {
    delete[] paradero.nombre;
    delete[] paradero.ubicacion.distrito;
    paradero.nombre = leerCadenaExacta(arch, ',');
    paradero.ubicacion.distrito = leerCadenaExacta(arch, ',');
    arch >> paradero.ubicacion.kilometro;
    arch.get();
    paradero.tieneDatos = true;
}

// La vuelta empieza al llegar al terminal más el descanso.
void calcularHorarios(struct NodoDoble* lista, struct Ruta& ruta) {
    int llegada = calcularIda(lista, ruta);
    calcularVuelta(lista, ruta, llegada + ruta.minutosDescanso);
}

// Ida: del primero al último siguiendo siguiente. También cuenta los
// paraderos y acumula la distancia. Devuelve la llegada (en minutos).
int calcularIda(struct NodoDoble* lista, struct Ruta& ruta) {
    struct NodoDoble* p = lista;
    int minutos = aMinutos(ruta.salida);
    ruta.cantidad = 0;
    ruta.distancia = 0;
    while (p) {
        if (p->anterior) {
            minutos += tiempoDeTramo(ruta, p->anterior->paradero, p->paradero,
                                     p->anterior == lista);
            ruta.distancia += distanciaEntre(p->anterior->paradero, p->paradero);
        }
        p->paradero.horario.ida = aHora(minutos);
        ruta.cantidad++;
        p = p->siguiente;
    }
    return minutos;
}

// Vuelta: primero llega al último nodo y luego regresa con anterior,
// sin invertir la lista.
void calcularVuelta(struct NodoDoble* lista, const struct Ruta& ruta, int minutos) {
    struct NodoDoble* ultimo = buscarUltimo(lista);
    struct NodoDoble* p = ultimo;
    while (p) {
        if (p->siguiente) {
            minutos += tiempoDeTramo(ruta, p->siguiente->paradero, p->paradero,
                                     p->siguiente == ultimo);
        }
        p->paradero.horario.vuelta = aHora(minutos);
        p = p->anterior;
    }
}

// Minutos para ir de desde a hasta: la parada en desde (salvo que sea el
// paradero donde empieza el sentido) más el tiempo de viaje.
int tiempoDeTramo(const struct Ruta& ruta, const struct Paradero& desde,
                  const struct Paradero& hasta, bool desdeEsInicio) {
    int minutos = minutosDeViaje(ruta, desde, hasta);
    if (not desdeEsInicio) {
        minutos += desde.minutosParada;
    }
    return minutos;
}

// Tiempo = distancia / velocidad, redondeado al minuto.
int minutosDeViaje(const struct Ruta& ruta, const struct Paradero& desde,
                   const struct Paradero& hasta) {
    double horas = distanciaEntre(desde, hasta) / ruta.velocidad;
    return (int)(horas * 60 + 0.5);
}

double distanciaEntre(const struct Paradero& desde, const struct Paradero& hasta) {
    double distancia = hasta.ubicacion.kilometro - desde.ubicacion.kilometro;
    if (distancia < 0) {
        distancia = -distancia;
    }
    return distancia;
}

int aMinutos(const struct Hora& hora) {
    return hora.hora * 60 + hora.minuto;
}

// Si se pasa de la medianoche, vuelve a empezar desde 00:00.
struct Hora aHora(int minutos) {
    struct Hora hora;
    minutos = minutos % MINUTOS_POR_DIA;
    hora.hora = minutos / 60;
    hora.minuto = minutos % 60;
    return hora;
}

void mostrarLista(const char* nombArch, const char* titulo, struct NodoDoble* lista,
                  const struct Ruta& ruta) {
    ofstream arch(nombArch, ios::out);
    if (not arch.is_open()) {
        cout << "ERROR: No se pudo abrir el archivo "
                << nombArch << endl;
        exit(1);
    }
    arch.precision(1);
    arch << fixed;
    imprimeTitulo(arch, titulo, ruta);
    imprimeEncabezado(arch, "IDA");
    imprimeEnOrden(arch, lista);
    imprimeEncabezado(arch, "VUELTA (RECORRIDO INVERSO)");
    imprimeEnOrdenInverso(arch, lista);
    imprimeResumen(arch, lista, ruta);
}

void imprimeTitulo(ofstream& arch, const char* titulo, const struct Ruta& ruta) {
    arch << "ITINERARIO DE LA RUTA " << titulo << endl;
    arch << "Salida: ";
    imprimeHora(arch, ruta.salida);
    arch << " | Velocidad: " << ruta.velocidad << " km/h | Descanso en terminal: "
            << ruta.minutosDescanso << " min" << endl;
}

void imprimeEncabezado(ofstream& arch, const char* sentido) {
    imprimeLinea(arch, '=', ANCHO_REPORTE);
    arch << sentido << endl;
    imprimeLinea(arch, '-', ANCHO_REPORTE);
    arch << right << setw(3) << "N" << setw(2) << "" << left << setw(8) << "CODIGO"
            << setw(28) << "PARADERO" << setw(18) << "DISTRITO" << right
            << setw(7) << "KM" << setw(9) << "PARADA" << setw(9) << "LLEGADA" << endl;
    imprimeLinea(arch, '-', ANCHO_REPORTE);
}

// Recorre del primero al último siguiendo el puntero siguiente.
void imprimeEnOrden(ofstream& arch, struct NodoDoble* lista) {
    struct NodoDoble* p = lista;
    int orden = 1;
    while (p) {
        imprimeParadero(arch, orden, p->paradero, p->paradero.horario.ida);
        orden++;
        p = p->siguiente;
    }
}

// Primero llega al último nodo y luego regresa con el puntero anterior.
void imprimeEnOrdenInverso(ofstream& arch, struct NodoDoble* lista) {
    struct NodoDoble* p = buscarUltimo(lista);
    int orden = 1;
    while (p) {
        imprimeParadero(arch, orden, p->paradero, p->paradero.horario.vuelta);
        orden++;
        p = p->anterior;
    }
}

void imprimeParadero(ofstream& arch, int orden, const struct Paradero& paradero,
                     const struct Hora& llegada) {
    arch << right << setw(3) << orden << setw(2) << "" << left << setw(8)
            << paradero.codigo << setw(28) << paradero.nombre << setw(18)
            << paradero.ubicacion.distrito << right << setw(7)
            << paradero.ubicacion.kilometro << setw(9) << paradero.minutosParada
            << setw(4) << "";
    imprimeHora(arch, llegada);
    arch << endl;
}

// La vuelta termina en el primer paradero; solo se imprime si la lista no está vacía.
void imprimeResumen(ofstream& arch, struct NodoDoble* lista, const struct Ruta& ruta) {
    imprimeLinea(arch, '=', ANCHO_REPORTE);
    arch << "Paraderos en la ruta: " << ruta.cantidad << endl;
    arch << "Distancia por sentido: " << ruta.distancia << " km" << endl;
    if (lista) {
        arch << "Llegada final de la vuelta: ";
        imprimeHora(arch, lista->paradero.horario.vuelta);
        arch << endl;
    }
    arch << "Cambios aplicados: " << ruta.cambios.aplicados << endl;
    arch << "Cambios ignorados: " << ruta.cambios.ignorados << endl;
    arch << "Paraderos eliminados por no tener datos: "
            << ruta.cambios.sinDatos << endl;
}

// La hora se imprime como hh:mm.
void imprimeHora(ofstream& arch, const struct Hora& hora) {
    arch.fill('0');
    arch << right << setw(2) << hora.hora << ':' << setw(2) << hora.minuto;
    arch.fill(' ');
}

void imprimeLinea(ofstream& arch, char car, int n) {
    for (int i = 0; i < n; i++) {
        arch.put(car);
    }
    arch << endl;
}

// delete[] sobre nullptr no hace nada, por eso no se valida.
void liberarParadero(struct Paradero& paradero) {
    delete[] paradero.codigo;
    delete[] paradero.nombre;
    delete[] paradero.ubicacion.distrito;
}

// Libera todos los nodos y sus cadenas; al terminar lista vale nullptr.
void eliminarLista(struct NodoDoble*& lista) {
    struct NodoDoble* sale;
    while (lista) {
        sale = lista;
        lista = lista->siguiente;
        liberarParadero(sale->paradero);
        delete sale;
    }
}

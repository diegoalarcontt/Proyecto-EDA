#ifndef SOPA_H
#define SOPA_H

#define MAX_TAMANO_SOPA 30
#define MAX_LARGO_PALABRA 50

typedef struct NodoPalabra {
    char palabra[MAX_LARGO_PALABRA];
    struct NodoPalabra *siguiente;
} NodoPalabra;

typedef struct NodoAdyacente {
    int destino;
    char direccion[3];
    struct NodoAdyacente *siguiente;
} NodoAdyacente;

typedef struct GrafoSopa {
    int cantidadVertices;
    NodoAdyacente **ady;
} GrafoSopa;

typedef struct SopaLetras {
    int tamano;
    char matriz[MAX_TAMANO_SOPA][MAX_TAMANO_SOPA];
    NodoPalabra *palabras;
    GrafoSopa *grafo;
} SopaLetras;

typedef struct Resultado {
    char palabra[MAX_LARGO_PALABRA];
    int encontrada;
    int filaInicio;
    int columnaInicio;
    int filaFin;
    int columnaFin;
    char direccion[3];
} Resultado;

void resolverSopaDesdeArchivo(const char *nombreEntrada, const char *nombreSalida);
void comprobarSopaDesdeArchivo(const char *nombreEntrada, const char *nombreSalida);

#endif
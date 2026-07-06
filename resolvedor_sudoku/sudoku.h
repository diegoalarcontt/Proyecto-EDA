#ifndef SUDOKU_H
#define SUDOKU_H

#define MAX_TAMANO 49

typedef struct Casilla {
    int id;
    int fila;
    int columna;
    int valor;
    int fija;
} Casilla;

typedef struct Tablero {
    int tamano;
    int tamano_cuadro;
    Casilla *casillas;
} Tablero;

typedef struct NodoAdy {
    int destino;
    struct NodoAdy *siguiente;
} NodoAdy;

typedef struct Grafo {
    int cantidad_vertices;
    NodoAdy **ady;
} Grafo;

int obtener_tamano_cuadro(int tamano);
int es_tamano_valido(int tamano);

int leer_tablero(char *nombre_archivo, int tamano, Tablero *tablero);
void liberar_tablero(Tablero *tablero);
void imprimir_tablero(Tablero *tablero);

Grafo *crear_grafo(int cantidad_vertices);
void agregar_arista(Grafo *grafo, int origen, int destino);
Grafo *construir_grafo_sudoku(Tablero *tablero);
void liberar_grafo(Grafo *grafo);

int tablero_tiene_conflictos(Tablero *tablero, Grafo *grafo);
int resolver_tablero(Tablero *tablero, Grafo *grafo);

#endif
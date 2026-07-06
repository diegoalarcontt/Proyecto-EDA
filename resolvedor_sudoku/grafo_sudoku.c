#include "sudoku.h"

#include <stdio.h>
#include <stdlib.h>

Grafo *crear_grafo(int cantidad_vertices) {
    Grafo *grafo = malloc(sizeof(Grafo));

    if (grafo == NULL) {
        printf("Error: no se pudo reservar memoria para el grafo.\n");
        return NULL;
    }

    grafo->cantidad_vertices = cantidad_vertices;
    grafo->ady = calloc((size_t)cantidad_vertices, sizeof(NodoAdy *));

    if (grafo->ady == NULL) {
        printf("Error: no se pudo reservar memoria para las listas del grafo.\n");
        free(grafo);
        return NULL;
    }

    return grafo;
}

void agregar_arista(Grafo *grafo, int origen, int destino) {
    NodoAdy *nodo = malloc(sizeof(NodoAdy));

    if (nodo == NULL) {
        printf("Error: no se pudo reservar memoria para una arista.\n");
        return;
    }

    nodo->destino = destino;
    nodo->siguiente = grafo->ady[origen];
    grafo->ady[origen] = nodo;
}

void agregar_par(Grafo *grafo, int primero, int segundo) {
    agregar_arista(grafo, primero, segundo);
    agregar_arista(grafo, segundo, primero);
}

int mismo_cuadro(Tablero *tablero, Casilla *primera, Casilla *segunda) {
    int primer_cuadro_fila = primera->fila / tablero->tamano_cuadro;
    int primer_cuadro_columna = primera->columna / tablero->tamano_cuadro;
    int segundo_cuadro_fila = segunda->fila / tablero->tamano_cuadro;
    int segundo_cuadro_columna = segunda->columna / tablero->tamano_cuadro;

    return primer_cuadro_fila == segundo_cuadro_fila && primer_cuadro_columna == segundo_cuadro_columna;
}

Grafo *construir_grafo_sudoku(Tablero *tablero) {
    int total_casillas = tablero->tamano * tablero->tamano;
    Grafo *grafo = crear_grafo(total_casillas);

    if (grafo == NULL) {
        return NULL;
    }

    for (int i = 0; i < total_casillas; i++) {
        for (int j = i + 1; j < total_casillas; j++) {
            Casilla *primera = &tablero->casillas[i];
            Casilla *segunda = &tablero->casillas[j];

            if (primera->fila == segunda->fila ||
                primera->columna == segunda->columna ||
                mismo_cuadro(tablero, primera, segunda)) {
                agregar_par(grafo, i, j);
            }
        }
    }

    return grafo;
}

void liberar_grafo(Grafo *grafo) {
    if (grafo == NULL) {
        return;
    }

    for (int i = 0; i < grafo->cantidad_vertices; i++) {
        NodoAdy *actual = grafo->ady[i];

        while (actual != NULL) {
            NodoAdy *siguiente = actual->siguiente;
            free(actual);
            actual = siguiente;
        }
    }

    free(grafo->ady);
    free(grafo);
}
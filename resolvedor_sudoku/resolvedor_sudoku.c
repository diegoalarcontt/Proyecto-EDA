#include "sudoku.h"

#include <stdlib.h>

int puede_colocar_valor(Tablero *tablero, Grafo *grafo, int id_casilla, int valor) {
    NodoAdy *actual = grafo->ady[id_casilla];

    while (actual != NULL) {
        if (tablero->casillas[actual->destino].valor == valor) {
            return 0;
        }
        actual = actual->siguiente;
    }

    return 1;
}

int tablero_tiene_conflictos(Tablero *tablero, Grafo *grafo) {
    for (int i = 0; i < grafo->cantidad_vertices; i++) {
        NodoAdy *actual = grafo->ady[i];
        int valor = tablero->casillas[i].valor;

        if (valor == 0) {
            continue;
        }

        while (actual != NULL) {
            if (actual->destino > i && tablero->casillas[actual->destino].valor == valor) {
                return 1;
            }
            actual = actual->siguiente;
        }
    }

    return 0;
}

int contar_candidatos(Tablero *tablero, Grafo *grafo, int id_casilla) {
    int cantidad = 0;

    for (int valor = 1; valor <= tablero->tamano; valor++) {
        if (puede_colocar_valor(tablero, grafo, id_casilla, valor)) {
            cantidad++;
        }
    }

    return cantidad;
}

int seleccionar_casilla_vacia(Tablero *tablero, Grafo *grafo) {
    int mejor_casilla = -1;
    int mejor_cantidad = MAX_TAMANO + 1;

    for (int i = 0; i < grafo->cantidad_vertices; i++) {
        int cantidad;

        if (tablero->casillas[i].valor != 0) {
            continue;
        }

        cantidad = contar_candidatos(tablero, grafo, i);

        if (cantidad == 0) {
            return -2;
        }

        if (cantidad < mejor_cantidad) {
            mejor_cantidad = cantidad;
            mejor_casilla = i;
        }
    }

    return mejor_casilla;
}

int resolver_tablero(Tablero *tablero, Grafo *grafo) {
    int id_casilla = seleccionar_casilla_vacia(tablero, grafo);

    if (id_casilla == -1) {
        return 1;
    }

    if (id_casilla == -2) {
        return 0;
    }

    for (int valor = 1; valor <= tablero->tamano; valor++) {
        if (puede_colocar_valor(tablero, grafo, id_casilla, valor)) {
            tablero->casillas[id_casilla].valor = valor;

            if (resolver_tablero(tablero, grafo)) {
                return 1;
            }

            tablero->casillas[id_casilla].valor = 0;
        }
    }

    return 0;
}
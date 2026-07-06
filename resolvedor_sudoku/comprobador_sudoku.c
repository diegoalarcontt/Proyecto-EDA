#include "sudoku.h"
#include "comprobador_sudoku.h"

#include <stdio.h>

int tablero_esta_completo(Tablero *tablero) {
    int total = tablero->tamano * tablero->tamano;

    for (int i = 0; i < total; i++) {
        if (tablero->casillas[i].valor == 0) {
            return 0;
        }
    }

    return 1;
}

int valores_en_rango(Tablero *tablero) {
    int total = tablero->tamano * tablero->tamano;

    for (int i = 0; i < total; i++) {
        int valor = tablero->casillas[i].valor;

        if (valor < 1 || valor > tablero->tamano) {
            return 0;
        }
    }

    return 1;
}

void comprobar_sudoku_desde_archivo(char *nombre_archivo, int tamano) {
    Tablero tablero;
    Grafo *grafo = NULL;

    tablero.tamano = 0;
    tablero.tamano_cuadro = 0;
    tablero.casillas = NULL;

    printf("\n===== COMPROBADOR DE SUDOKU =====\n");

    if (!leer_tablero(nombre_archivo, tamano, &tablero)) {
        printf("No se pudo leer el tablero.\n");
        return;
    }

    grafo = construir_grafo_sudoku(&tablero);

    if (grafo == NULL) {
        liberar_tablero(&tablero);
        return;
    }

    printf("\nTablero leido:\n");
    imprimir_tablero(&tablero);

    if (!tablero_esta_completo(&tablero)) {
        printf("\nResultado: Sudoku incorrecto.\n");
        printf("Motivo: el tablero tiene casillas vacias representadas con 0.\n");
    } else if (!valores_en_rango(&tablero)) {
        printf("\nResultado: Sudoku incorrecto.\n");
        printf("Motivo: existen valores fuera del rango permitido.\n");
    } else if (tablero_tiene_conflictos(&tablero, grafo)) {
        printf("\nResultado: Sudoku incorrecto.\n");
        printf("Motivo: hay numeros repetidos en alguna fila, columna o subcuadro.\n");
    } else {
        printf("\nResultado: Sudoku correcto.\n");
        printf("El tablero esta completo y no presenta conflictos.\n");
    }

    liberar_grafo(grafo);
    liberar_tablero(&tablero);
}
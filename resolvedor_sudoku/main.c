#include "sudoku.h"
#include "comprobador_sudoku.h"

#include <stdio.h>

void ejecutar_resolvedor(char *nombre_archivo, int tamano) {
    Tablero tablero;
    Grafo *grafo = NULL;

    tablero.tamano = 0;
    tablero.tamano_cuadro = 0;
    tablero.casillas = NULL;

    if (!leer_tablero(nombre_archivo, tamano, &tablero)) {
        return;
    }

    grafo = construir_grafo_sudoku(&tablero);

    if (grafo == NULL) {
        liberar_tablero(&tablero);
        return;
    }

    if (tablero_tiene_conflictos(&tablero, grafo)) {
        printf("Error: el tablero inicial tiene conflictos.\n");
        liberar_grafo(grafo);
        liberar_tablero(&tablero);
        return;
    }

    printf("\n===== RESOLVEDOR DE SUDOKU =====\n");
    printf("\nTablero inicial:\n");
    imprimir_tablero(&tablero);

    if (resolver_tablero(&tablero, grafo)) {
        printf("\nSolucion encontrada:\n");
        imprimir_tablero(&tablero);
    } else {
        printf("\nNo se encontro solucion.\n");
    }

    liberar_grafo(grafo);
    liberar_tablero(&tablero);
}

int main(int argc, char *argv[]) {
    int tamano;
    int opcion;

    if (argc != 2) {
        printf("Uso: %s archivo.txt\n", argv[0]);
        return 1;
    }

    printf("Ingrese el lado N del sudoku (4, 9, 16, 25, 36 o 49): ");

    if (scanf("%d", &tamano) != 1) {
        printf("Error: el tamano ingresado no es valido.\n");
        return 1;
    }

    if (!es_tamano_valido(tamano)) {
        printf("Error: el tamano debe ser 4, 9, 16, 25, 36 o 49.\n");
        return 1;
    }

    do {
        printf("\n===== MENU SUDOKU =====\n");
        printf("1. Resolver Sudoku\n");
        printf("2. Comprobar Sudoku resuelto\n");
        printf("3. Salir\n");
        printf("Seleccione una opcion: ");
        scanf("%d", &opcion);

        if (opcion == 1) {
            ejecutar_resolvedor(argv[1], tamano);
        } else if (opcion == 2) {
            comprobar_sudoku_desde_archivo(argv[1], tamano);
        } else if (opcion == 3) {
            printf("\nSaliendo del programa...\n");
        } else {
            printf("\nOpcion invalida.\n");
        }

    } while (opcion != 3);

    return 0;
}
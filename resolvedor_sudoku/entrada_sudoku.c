#include "sudoku.h"

#include <stdio.h>
#include <stdlib.h>

int obtener_tamano_cuadro(int tamano) {
    for (int i = 1; i <= MAX_TAMANO; i++) {
        if (i * i == tamano) {
            return i;
        }
    }

    return 0;
}

int es_tamano_valido(int tamano) {
    return tamano >= 4 && tamano <= MAX_TAMANO && obtener_tamano_cuadro(tamano) > 0;
}

void leer_linea(char *linea, int fila, Tablero *tablero) {
    char *actual = linea;

    for (int columna = 0; columna < tablero->tamano; columna++) {
        char *fin = NULL;
        long valor = strtol(actual, &fin, 10);
        int indice = fila * tablero->tamano + columna;

        tablero->casillas[indice].id = indice;
        tablero->casillas[indice].fila = fila;
        tablero->casillas[indice].columna = columna;
        tablero->casillas[indice].valor = (int)valor;
        tablero->casillas[indice].fija = valor != 0;

        actual = fin + 1;
    }
}

int leer_tablero(char *nombre_archivo, int tamano, Tablero *tablero) {
    FILE *archivo = NULL;
    char linea[1024];
    int total_casillas = tamano * tamano;

    tablero->tamano = tamano;
    tablero->tamano_cuadro = obtener_tamano_cuadro(tamano);
    tablero->casillas = NULL;

    archivo = fopen(nombre_archivo, "r");
    if (archivo == NULL) {
        printf("Error: no se pudo abrir el archivo.\n");
        return 0;
    }

    tablero->casillas = calloc((size_t)total_casillas, sizeof(Casilla));
    if (tablero->casillas == NULL) {
        printf("Error: no se pudo reservar memoria para el tablero.\n");
        fclose(archivo);
        return 0;
    }

    for (int fila = 0; fila < tamano; fila++) {
        if (fgets(linea, sizeof(linea), archivo) == NULL) {
            printf("Error: no se pudo leer una fila del archivo.\n");
            fclose(archivo);
            liberar_tablero(tablero);
            return 0;
        }

        leer_linea(linea, fila, tablero);
    }

    fclose(archivo);
    return 1;
}

void liberar_tablero(Tablero *tablero) {
    if (tablero == NULL) {
        return;
    }

    free(tablero->casillas);
    tablero->casillas = NULL;
    tablero->tamano = 0;
    tablero->tamano_cuadro = 0;
}

int ancho_numero(int valor) {
    int ancho = 1;

    while (valor >= 10) {
        valor /= 10;
        ancho++;
    }

    return ancho;
}

void imprimir_tablero(Tablero *tablero) {
    int ancho = ancho_numero(tablero->tamano);

    for (int fila = 0; fila < tablero->tamano; fila++) {
        for (int columna = 0; columna < tablero->tamano; columna++) {
            int indice = fila * tablero->tamano + columna;
            printf("%*d", ancho, tablero->casillas[indice].valor);

            if (columna < tablero->tamano - 1) {
                printf(";");
            }
        }
        printf("\n");
    }
}
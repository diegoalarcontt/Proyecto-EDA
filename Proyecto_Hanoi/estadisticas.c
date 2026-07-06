#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "estadisticas.h"

void agregarEstadistica(Estadistica lista[], int *cantidad, int discos, int movimientos, int movimientosMinimos, const char *tipo) {
    if (*cantidad >= MAX_ESTADISTICAS) {
        printf("No se pueden guardar mas estadisticas.\n");
        return;
    }

    lista[*cantidad].numero = *cantidad + 1;
    lista[*cantidad].discos = discos;
    lista[*cantidad].movimientos = movimientos;
    lista[*cantidad].movimientosMinimos = movimientosMinimos;

    strncpy(lista[*cantidad].tipo, tipo, 29);
    lista[*cantidad].tipo[29] = '\0';

    (*cantidad)++;
}

void mostrarEstadisticas(Estadistica lista[], int cantidad) {
    if (cantidad == 0) {
        printf("\nNo hay estadisticas registradas.\n");
        return;
    }

    printf("\n===== ESTADISTICAS ORDENADAS =====\n");
    printf("N | Tipo                 | Discos | Movimientos | Minimos\n");
    printf("----------------------------------------------------------\n");

    for (int i = 0; i < cantidad; i++) {
        printf("%d | %-20s | %-6d | %-11d | %-7d\n",
               lista[i].numero,
               lista[i].tipo,
               lista[i].discos,
               lista[i].movimientos,
               lista[i].movimientosMinimos);
    }

    printf("----------------------------------------------------------\n");
}

void mezclar(Estadistica lista[], int izquierda, int medio, int derecha) {
    int n1 = medio - izquierda + 1;
    int n2 = derecha - medio;

    Estadistica *L = (Estadistica *)malloc(n1 * sizeof(Estadistica));
    Estadistica *R = (Estadistica *)malloc(n2 * sizeof(Estadistica));

    if (L == NULL || R == NULL) {
        printf("Error de memoria en Merge Sort.\n");
        free(L);
        free(R);
        return;
    }

    for (int i = 0; i < n1; i++) {
        L[i] = lista[izquierda + i];
    }

    for (int j = 0; j < n2; j++) {
        R[j] = lista[medio + 1 + j];
    }

    int i = 0;
    int j = 0;
    int k = izquierda;

    while (i < n1 && j < n2) {
        if (L[i].movimientos <= R[j].movimientos) {
            lista[k] = L[i];
            i++;
        } else {
            lista[k] = R[j];
            j++;
        }
        k++;
    }

    while (i < n1) {
        lista[k] = L[i];
        i++;
        k++;
    }

    while (j < n2) {
        lista[k] = R[j];
        j++;
        k++;
    }

    free(L);
    free(R);
}

void mergeSortEstadisticas(Estadistica lista[], int izquierda, int derecha) {
    if (izquierda < derecha) {
        int medio = izquierda + (derecha - izquierda) / 2;

        mergeSortEstadisticas(lista, izquierda, medio);
        mergeSortEstadisticas(lista, medio + 1, derecha);

        mezclar(lista, izquierda, medio, derecha);
    }
}

void ordenarEstadisticasPorMovimientos(Estadistica lista[], int cantidad) {
    if (cantidad > 1) {
        mergeSortEstadisticas(lista, 0, cantidad - 1);
    }
}
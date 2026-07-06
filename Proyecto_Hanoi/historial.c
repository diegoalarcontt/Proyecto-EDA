#include <stdio.h>
#include <stdlib.h>
#include "historial.h"

void agregarMovimiento(NodoMovimiento **historial, int numeroMovimiento, int disco, char origen, char destino) {
    NodoMovimiento *nuevo = (NodoMovimiento *)malloc(sizeof(NodoMovimiento));

    if (nuevo == NULL) {
        printf("Error al reservar memoria para el historial.\n");
        return;
    }

    nuevo->numeroMovimiento = numeroMovimiento;
    nuevo->disco = disco;
    nuevo->origen = origen;
    nuevo->destino = destino;
    nuevo->siguiente = NULL;

    if (*historial == NULL) {
        *historial = nuevo;
    } else {
        NodoMovimiento *actual = *historial;

        while (actual->siguiente != NULL) {
            actual = actual->siguiente;
        }

        actual->siguiente = nuevo;
    }
}

void mostrarHistorial(NodoMovimiento *historial) {
    if (historial == NULL) {
        printf("\nNo hay movimientos registrados.\n");
        return;
    }

    printf("\n===== HISTORIAL DE MOVIMIENTOS =====\n");

    NodoMovimiento *actual = historial;

    while (actual != NULL) {
        printf("%d. Disco %d: %c -> %c\n",
               actual->numeroMovimiento,
               actual->disco,
               actual->origen,
               actual->destino);

        actual = actual->siguiente;
    }

    printf("====================================\n");
}

void liberarHistorial(NodoMovimiento *historial) {
    NodoMovimiento *actual = historial;

    while (actual != NULL) {
        NodoMovimiento *temp = actual;
        actual = actual->siguiente;
        free(temp);
    }
}
#include <stdio.h>
#include <stdlib.h>
#include "hanoi.h"
#include "comprobador_hanoi.h"

void agregarInstruccion(NodoInstruccion **lista, char origen, char destino) {
    NodoInstruccion *nuevo = (NodoInstruccion *)malloc(sizeof(NodoInstruccion));

    if (nuevo == NULL) {
        printf("Error: no se pudo reservar memoria para la instruccion.\n");
        return;
    }

    nuevo->origen = origen;
    nuevo->destino = destino;
    nuevo->siguiente = NULL;

    if (*lista == NULL) {
        *lista = nuevo;
    } else {
        NodoInstruccion *actual = *lista;

        while (actual->siguiente != NULL) {
            actual = actual->siguiente;
        }

        actual->siguiente = nuevo;
    }
}

void mostrarInstrucciones(NodoInstruccion *lista) {
    int contador = 1;
    NodoInstruccion *actual = lista;

    if (actual == NULL) {
        printf("\nNo hay instrucciones cargadas.\n");
        return;
    }

    printf("\n===== INSTRUCCIONES LEIDAS =====\n");

    while (actual != NULL) {
        printf("%d. %c -> %c\n", contador, actual->origen, actual->destino);
        actual = actual->siguiente;
        contador++;
    }

    printf("================================\n");
}

void liberarInstrucciones(NodoInstruccion *lista) {
    NodoInstruccion *actual = lista;

    while (actual != NULL) {
        NodoInstruccion *temp = actual;
        actual = actual->siguiente;
        free(temp);
    }
}

void comprobarHanoiDesdeArchivo(const char *nombreArchivo) {
    FILE *archivo = fopen(nombreArchivo, "r");

    if (archivo == NULL) {
        printf("Error: no se pudo abrir el archivo %s\n", nombreArchivo);
        return;
    }

    Pila torres[3];
    NodoInstruccion *instrucciones = NULL;
    NodoInstruccion *actual = NULL;

    int cantidadDiscos;
    int movimientosValidos = 0;
    int esValido = 1;

    char origen;
    char destino;

    if (fscanf(archivo, "%d", &cantidadDiscos) != 1) {
        printf("Error: el archivo no contiene una cantidad de discos valida.\n");
        fclose(archivo);
        return;
    }

    if (cantidadDiscos < 1 || cantidadDiscos > MAX_DISCOS) {
        printf("Error: la cantidad de discos debe estar entre 1 y %d.\n", MAX_DISCOS);
        fclose(archivo);
        return;
    }

    while (fscanf(archivo, " %c %c", &origen, &destino) == 2) {
        agregarInstruccion(&instrucciones, origen, destino);
    }

    fclose(archivo);

    printf("\n===== COMPROBADOR TORRES DE HANOI =====\n");
    printf("Archivo leido: %s\n", nombreArchivo);
    printf("Cantidad de discos: %d\n", cantidadDiscos);

    mostrarInstrucciones(instrucciones);

    inicializarJuego(torres, cantidadDiscos);

    printf("\nEstado inicial:");
    mostrarTorres(torres, cantidadDiscos);

    actual = instrucciones;

    while (actual != NULL) {
        printf("\nComprobando movimiento %d: %c -> %c\n",
               movimientosValidos + 1,
               actual->origen,
               actual->destino);

        int discoMovido = moverDisco(torres, actual->origen, actual->destino);

        if (discoMovido == 0) {
            printf("\nResultado: la secuencia NO es valida.\n");
            printf("Motivo: se encontro un movimiento ilegal.\n");

            esValido = 0;
            break;
        }

        movimientosValidos++;
        actual = actual->siguiente;
    }

    printf("\nEstado final:");
    mostrarTorres(torres, cantidadDiscos);

    if (esValido && juegoTerminado(torres, cantidadDiscos)) {
        printf("\nResultado: la secuencia es valida y resuelve el puzzle.\n");
        printf("Movimientos usados: %d\n", movimientosValidos);
        printf("Movimientos minimos: %d\n", movimientosMinimos(cantidadDiscos));

        if (movimientosValidos == movimientosMinimos(cantidadDiscos)) {
            printf("La solucion es optima.\n");
        } else {
            printf("La solucion es valida, pero no es optima.\n");
        }
    } else if (esValido && !juegoTerminado(torres, cantidadDiscos)) {
        printf("\nResultado: la secuencia es valida, pero NO resuelve el puzzle.\n");
        printf("Movimientos usados: %d\n", movimientosValidos);
    }

    liberarInstrucciones(instrucciones);
}
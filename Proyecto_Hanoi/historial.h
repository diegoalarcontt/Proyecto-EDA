#ifndef HISTORIAL_H
#define HISTORIAL_H

typedef struct NodoMovimiento {
    int numeroMovimiento;
    int disco;
    char origen;
    char destino;
    struct NodoMovimiento *siguiente;
} NodoMovimiento;

void agregarMovimiento(NodoMovimiento **historial, int numeroMovimiento, int disco, char origen, char destino);
void mostrarHistorial(NodoMovimiento *historial);
void liberarHistorial(NodoMovimiento *historial);

#endif
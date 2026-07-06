#ifndef COMPROBADOR_HANOI_H
#define COMPROBADOR_HANOI_H

typedef struct NodoInstruccion {
    char origen;
    char destino;
    struct NodoInstruccion *siguiente;
} NodoInstruccion;

void agregarInstruccion(NodoInstruccion **lista, char origen, char destino);
void mostrarInstrucciones(NodoInstruccion *lista);
void liberarInstrucciones(NodoInstruccion *lista);
void comprobarHanoiDesdeArchivo(const char *nombreArchivo);

#endif
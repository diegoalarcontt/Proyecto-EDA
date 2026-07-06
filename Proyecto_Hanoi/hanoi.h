#ifndef HANOI_H
#define HANOI_H
#include <stdio.h>

#define MAX_DISCOS 7

typedef struct {
    int discos[MAX_DISCOS];
    int tope;
    char nombre;
} Pila;

void inicializarPila(Pila *pila, char nombre);
int pilaVacia(Pila *pila);
int pilaLlena(Pila *pila);
void apilar(Pila *pila, int disco);
int desapilar(Pila *pila);
int verTope(Pila *pila);

void inicializarJuego(Pila torres[], int cantidadDiscos);
void mostrarTorres(Pila torres[], int cantidadDiscos);

int obtenerIndiceTorre(char letra);
int moverDisco(Pila torres[], char origen, char destino);
int juegoTerminado(Pila torres[], int cantidadDiscos);

void resolverHanoi(int n, char origen, char auxiliar, char destino, int *contador);
int movimientosMinimos(int cantidadDiscos);

void comprobarDesdeArchivo(const char *nombreArchivo);
int buscarTorreDisco(Pila torres[], int disco);
void resolverDesdeEstadoRec(Pila torres[], int disco, int destino, int *contador);
void resolverEstadoDesdeArchivo(const char *nombreArchivo);

void resolverDesdeEstadoRecArchivo(Pila torres[], int disco, int destino, int *contador, FILE *salida);
void resolverEstadoDesdeArchivoConSalida(const char *nombreEntrada, const char *nombreSalida);
#endif
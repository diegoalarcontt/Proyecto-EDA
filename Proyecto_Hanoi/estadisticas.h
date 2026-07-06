#ifndef ESTADISTICAS_H
#define ESTADISTICAS_H

#define MAX_ESTADISTICAS 50

typedef struct {
    int numero;
    int discos;
    int movimientos;
    int movimientosMinimos;
    char tipo[30];
} Estadistica;

void agregarEstadistica(Estadistica lista[], int *cantidad, int discos, int movimientos, int movimientosMinimos, const char *tipo);
void mostrarEstadisticas(Estadistica lista[], int cantidad);
void ordenarEstadisticasPorMovimientos(Estadistica lista[], int cantidad);

#endif
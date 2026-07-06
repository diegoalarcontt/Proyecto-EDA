#include <stdio.h>
#include "hanoi.h"
#include "historial.h"
#include "estadisticas.h"
#include "comprobador_hanoi.h"

int main() {
    Pila torres[3];
    NodoMovimiento *historial = NULL;
    Estadistica estadisticas[MAX_ESTADISTICAS];

    int cantidadEstadisticas = 0;
    int cantidadDiscos;
    int opcion;
    int movimientos;
    int contadorSolucion;
    int discoMovido;

    char origen;
    char destino;

    do {
        printf("\n===== TORRES DE HANOI =====\n");
        printf("1. Jugar manualmente\n");
        printf("2. Ver solucion automatica desde inicio clasico\n");
        printf("3. Comprobar movimientos desde archivo\n");
        printf("4. Resolver estado inicial desde archivo\n");
        printf("5. Ver estadisticas ordenadas por movimientos\n");
        printf("6. Salir\n");
        printf("Seleccione una opcion: ");
        scanf("%d", &opcion);

        if (opcion == 1) {
            movimientos = 0;
            historial = NULL;

            printf("\nIngrese cantidad de discos, maximo 7: ");
            scanf("%d", &cantidadDiscos);

            if (cantidadDiscos < 1 || cantidadDiscos > MAX_DISCOS) {
                printf("Cantidad invalida. Debe ser entre 1 y 7.\n");
            } else {
                inicializarJuego(torres, cantidadDiscos);

                while (!juegoTerminado(torres, cantidadDiscos)) {
                    mostrarTorres(torres, cantidadDiscos);

                    printf("\nIngrese torre origen A/B/C o H para ver historial: ");
                    scanf(" %c", &origen);

                    if (origen == 'H' || origen == 'h') {
                        mostrarHistorial(historial);
                    } else {
                        printf("Ingrese torre destino A/B/C: ");
                        scanf(" %c", &destino);

                        discoMovido = moverDisco(torres, origen, destino);

                        if (discoMovido != 0) {
                            movimientos++;
                            agregarMovimiento(&historial, movimientos, discoMovido, origen, destino);
                        }

                        printf("Movimientos realizados: %d\n", movimientos);
                        printf("Movimientos minimos desde inicio clasico: %d\n", movimientosMinimos(cantidadDiscos));
                    }
                }

                mostrarTorres(torres, cantidadDiscos);

                printf("\nFelicitaciones, resolviste las Torres de Hanoi.\n");
                printf("Cantidad total de movimientos: %d\n", movimientos);
                printf("Cantidad minima desde inicio clasico: %d\n", movimientosMinimos(cantidadDiscos));

                agregarEstadistica(
                    estadisticas,
                    &cantidadEstadisticas,
                    cantidadDiscos,
                    movimientos,
                    movimientosMinimos(cantidadDiscos),
                    "Manual"
                );

                mostrarHistorial(historial);
                liberarHistorial(historial);
                historial = NULL;
            }

        } else if (opcion == 2) {
            contadorSolucion = 0;

            printf("\nIngrese cantidad de discos, maximo 7: ");
            scanf("%d", &cantidadDiscos);

            if (cantidadDiscos < 1 || cantidadDiscos > MAX_DISCOS) {
                printf("Cantidad invalida. Debe ser entre 1 y 7.\n");
            } else {
                printf("\n===== SOLUCION AUTOMATICA CLASICA =====\n");
                printf("Cantidad de discos: %d\n", cantidadDiscos);
                printf("Movimientos minimos esperados: %d\n\n", movimientosMinimos(cantidadDiscos));

                resolverHanoi(cantidadDiscos, 'A', 'B', 'C', &contadorSolucion);

                printf("\nTotal de movimientos realizados por el algoritmo: %d\n", contadorSolucion);

                agregarEstadistica(
                    estadisticas,
                    &cantidadEstadisticas,
                    cantidadDiscos,
                    contadorSolucion,
                    movimientosMinimos(cantidadDiscos),
                    "Solucion automatica"
                );
            }

        } else if (opcion == 3) {
            comprobarHanoiDesdeArchivo("hanoi_movimientos.txt");

        } else if (opcion == 4) {
            resolverEstadoDesdeArchivoConSalida("hanoi_estado.txt", "hanoi_salida.txt");

        } else if (opcion == 5) {
            ordenarEstadisticasPorMovimientos(estadisticas, cantidadEstadisticas);
            mostrarEstadisticas(estadisticas, cantidadEstadisticas);

        } else if (opcion == 6) {
            printf("\nSaliendo del programa...\n");

        } else {
            printf("\nOpcion invalida.\n");
        }

    } while (opcion != 6);

    return 0;
}
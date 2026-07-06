#include <stdio.h>
#include "sopa.h"

int main() {
    int opcion;

    do {
        printf("\n===== SOPA DE LETRAS =====\n");
        printf("1. Resolver sopa de letras\n");
        printf("2. Comprobar sopa de letras\n");
        printf("3. Salir\n");
        printf("Seleccione una opcion: ");
        scanf("%d", &opcion);

        if (opcion == 1) {
            resolverSopaDesdeArchivo("sopa_ejemplo_grande.txt", "sopa_salida.txt");
        } else if (opcion == 2) {
            comprobarSopaDesdeArchivo("sopa_comprobar_grande.txt", "sopa_comprobacion_salida.txt");
        } else if (opcion == 3) {
            printf("\nSaliendo del programa...\n");
        } else {
            printf("\nOpcion invalida.\n");
        }

    } while (opcion != 3);

    return 0;
}
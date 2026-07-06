#include <stdio.h>
#include "hanoi.h"
#include <stdlib.h>
#include <string.h>

void inicializarPila(Pila *pila, char nombre) {
    pila->tope = -1;
    pila->nombre = nombre;
}

int pilaVacia(Pila *pila) {
    return pila->tope == -1;
}

int pilaLlena(Pila *pila) {
    return pila->tope == MAX_DISCOS - 1;
}

void apilar(Pila *pila, int disco) {
    if (!pilaLlena(pila)) {
        pila->tope++;
        pila->discos[pila->tope] = disco;
    }
}

int desapilar(Pila *pila) {
    if (!pilaVacia(pila)) {
        int disco = pila->discos[pila->tope];
        pila->tope--;
        return disco;
    }

    return -1;
}

int verTope(Pila *pila) {
    if (!pilaVacia(pila)) {
        return pila->discos[pila->tope];
    }

    return -1;
}

void inicializarJuego(Pila torres[], int cantidadDiscos) {
    inicializarPila(&torres[0], 'A');
    inicializarPila(&torres[1], 'B');
    inicializarPila(&torres[2], 'C');

    for (int i = cantidadDiscos; i >= 1; i--) {
        apilar(&torres[0], i);
    }
}

void mostrarTorres(Pila torres[], int cantidadDiscos) {
    printf("\n====== ESTADO DE LAS TORRES ======\n");

    for (int i = 0; i < 3; i++) {
        printf("Torre %c: ", torres[i].nombre);

        if (pilaVacia(&torres[i])) {
            printf("vacia");
        } else {
            for (int j = 0; j <= torres[i].tope; j++) {
                printf("%d ", torres[i].discos[j]);
            }
        }

        printf("\n");
    }

    printf("==================================\n");
}

int obtenerIndiceTorre(char letra) {
    if (letra == 'A' || letra == 'a') {
        return 0;
    }

    if (letra == 'B' || letra == 'b') {
        return 1;
    }

    if (letra == 'C' || letra == 'c') {
        return 2;
    }

    return -1;
}

int moverDisco(Pila torres[], char origen, char destino) {
    int indiceOrigen = obtenerIndiceTorre(origen);
    int indiceDestino = obtenerIndiceTorre(destino);

    if (indiceOrigen == -1 || indiceDestino == -1) {
        printf("Movimiento invalido: torre inexistente.\n");
        return 0;
    }

    if (indiceOrigen == indiceDestino) {
        printf("Movimiento invalido: origen y destino son iguales.\n");
        return 0;
    }

    if (pilaVacia(&torres[indiceOrigen])) {
        printf("Movimiento invalido: la torre de origen esta vacia.\n");
        return 0;
    }

    int discoOrigen = verTope(&torres[indiceOrigen]);
    int discoDestino = verTope(&torres[indiceDestino]);

    if (!pilaVacia(&torres[indiceDestino]) && discoOrigen > discoDestino) {
        printf("Movimiento invalido: no puedes poner un disco grande sobre uno pequeno.\n");
        return 0;
    }

    int disco = desapilar(&torres[indiceOrigen]);
    apilar(&torres[indiceDestino], disco);

    printf("Movimiento realizado: disco %d de %c a %c.\n",
           disco,
           torres[indiceOrigen].nombre,
           torres[indiceDestino].nombre);

    return disco;
}

int juegoTerminado(Pila torres[], int cantidadDiscos) {
    return torres[2].tope == cantidadDiscos - 1;
}

void resolverHanoi(int n, char origen, char auxiliar, char destino, int *contador) {
    if (n == 1) {
        (*contador)++;
        printf("%d. Mover disco 1 de %c a %c\n", *contador, origen, destino);
        return;
    }

    resolverHanoi(n - 1, origen, destino, auxiliar, contador);

    (*contador)++;
    printf("%d. Mover disco %d de %c a %c\n", *contador, n, origen, destino);

    resolverHanoi(n - 1, auxiliar, origen, destino, contador);
}

int movimientosMinimos(int cantidadDiscos) {
    int resultado = 1;

    for (int i = 0; i < cantidadDiscos; i++) {
        resultado = resultado * 2;
    }

    return resultado - 1;
}
void comprobarDesdeArchivo(const char *nombreArchivo) {
    FILE *archivo = fopen(nombreArchivo, "r");

    if (archivo == NULL) {
        printf("No se pudo abrir el archivo %s\n", nombreArchivo);
        return;
    }

    Pila torres[3];
    int cantidadDiscos;
    char origen;
    char destino;
    int movimientos = 0;
    int discoMovido;
    int esValido = 1;

    fscanf(archivo, "%d", &cantidadDiscos);

    if (cantidadDiscos < 1 || cantidadDiscos > MAX_DISCOS) {
        printf("Cantidad de discos invalida en el archivo.\n");
        fclose(archivo);
        return;
    }

    inicializarJuego(torres, cantidadDiscos);

    printf("\n===== COMPROBACION DESDE ARCHIVO =====\n");
    printf("Archivo: %s\n", nombreArchivo);
    printf("Cantidad de discos: %d\n", cantidadDiscos);

    while (fscanf(archivo, " %c %c", &origen, &destino) == 2) {
        printf("\nMovimiento leido: %c -> %c\n", origen, destino);

        discoMovido = moverDisco(torres, origen, destino);

        if (discoMovido == 0) {
            printf("El archivo contiene un movimiento invalido.\n");
            esValido = 0;
            break;
        }

        movimientos++;
    }

    fclose(archivo);

    mostrarTorres(torres, cantidadDiscos);

    if (esValido && juegoTerminado(torres, cantidadDiscos)) {
        printf("\nResultado: la secuencia es valida y resuelve el puzzle.\n");
        printf("Movimientos usados: %d\n", movimientos);
        printf("Movimientos minimos: %d\n", movimientosMinimos(cantidadDiscos));
    } else if (esValido && !juegoTerminado(torres, cantidadDiscos)) {
        printf("\nResultado: la secuencia es valida, pero NO resuelve el puzzle.\n");
        printf("Movimientos usados: %d\n", movimientos);
    } else {
        printf("\nResultado: la secuencia NO es valida.\n");
        printf("Movimientos realizados antes del error: %d\n", movimientos);
    }
}
int buscarTorreDisco(Pila torres[], int disco) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j <= torres[i].tope; j++) {
            if (torres[i].discos[j] == disco) {
                return i;
            }
        }
    }

    return -1;
}

int obtenerTorreAuxiliar(int origen, int destino) {
    return 3 - origen - destino;
}

void resolverDesdeEstadoRec(Pila torres[], int disco, int destino, int *contador) {
    if (disco <= 0) {
        return;
    }

    int origen = buscarTorreDisco(torres, disco);

    if (origen == -1) {
        printf("Error: no se encontro el disco %d.\n", disco);
        return;
    }

    if (origen == destino) {
        resolverDesdeEstadoRec(torres, disco - 1, destino, contador);
    } else {
        int auxiliar = obtenerTorreAuxiliar(origen, destino);

        resolverDesdeEstadoRec(torres, disco - 1, auxiliar, contador);

        printf("%d) ", *contador + 1);
        int discoMovido = moverDisco(torres, torres[origen].nombre, torres[destino].nombre);

        if (discoMovido != 0) {
            (*contador)++;
        } else {
            printf("Error al intentar resolver automaticamente.\n");
            return;
        }

        resolverDesdeEstadoRec(torres, disco - 1, destino, contador);
    }
}

void leerTorreDesdeLinea(Pila *torre, char linea[], int cantidadDiscos, int usados[], int *estadoValido) {
    int discosTemporales[MAX_DISCOS];
    int cantidad = 0;

    char *token = strtok(linea, ";\n\r ");

    if (token == NULL) {
        return;
    }

    if (atoi(token) == 0) {
        token = strtok(NULL, ";\n\r ");

        if (token != NULL) {
            *estadoValido = 0;
        }

        return;
    }

    while (token != NULL) {
        int disco = atoi(token);

        if (disco < 1 || disco > cantidadDiscos) {
            *estadoValido = 0;
            return;
        }

        if (usados[disco] == 1) {
            *estadoValido = 0;
            return;
        }

        discosTemporales[cantidad] = disco;
        usados[disco] = 1;
        cantidad++;

        token = strtok(NULL, ";\n\r ");
    }

    for (int i = 0; i < cantidad - 1; i++) {
        if (discosTemporales[i] > discosTemporales[i + 1]) {
            *estadoValido = 0;
            return;
        }
    }

    for (int i = cantidad - 1; i >= 0; i--) {
        apilar(torre, discosTemporales[i]);
    }
}

void resolverEstadoDesdeArchivo(const char *nombreArchivo) {
    FILE *archivo = fopen(nombreArchivo, "r");

    if (archivo == NULL) {
        printf("No se pudo abrir el archivo %s\n", nombreArchivo);
        return;
    }

    Pila torres[3];
    int cantidadDiscos;
    int contador = 0;
    int estadoValido = 1;
    int usados[MAX_DISCOS + 1] = {0};
    char linea[100];

    fscanf(archivo, "%d", &cantidadDiscos);
    fgets(linea, sizeof(linea), archivo);

    if (cantidadDiscos < 1 || cantidadDiscos > MAX_DISCOS) {
        printf("Cantidad de discos invalida en el archivo.\n");
        fclose(archivo);
        return;
    }

    inicializarPila(&torres[0], 'A');
    inicializarPila(&torres[1], 'B');
    inicializarPila(&torres[2], 'C');

    for (int i = 0; i < 3; i++) {
        if (fgets(linea, sizeof(linea), archivo) == NULL) {
            estadoValido = 0;
            break;
        }

        leerTorreDesdeLinea(&torres[i], linea, cantidadDiscos, usados, &estadoValido);
    }

    fclose(archivo);

    for (int i = 1; i <= cantidadDiscos; i++) {
        if (usados[i] == 0) {
            estadoValido = 0;
        }
    }

    if (!estadoValido) {
        printf("\nEl estado inicial del archivo no es valido.\n");
        printf("Revise que no falten discos, que no se repitan y que no haya discos grandes sobre pequenos.\n");
        return;
    }

    printf("\n===== RESOLVER ESTADO DESDE ARCHIVO =====\n");
    printf("Archivo: %s\n", nombreArchivo);
    printf("Cantidad de discos: %d\n", cantidadDiscos);

    printf("\nEstado inicial:\n");
    mostrarTorres(torres, cantidadDiscos);

    printf("\nPasos para llevar todos los discos a la Torre C:\n");

    resolverDesdeEstadoRec(torres, cantidadDiscos, 2, &contador);

    printf("\nEstado final:\n");
    mostrarTorres(torres, cantidadDiscos);

    if (juegoTerminado(torres, cantidadDiscos)) {
        printf("\nResultado: puzzle resuelto correctamente.\n");
        printf("Cantidad de movimientos realizados: %d\n", contador);
    } else {
        printf("\nResultado: no se logro resolver el puzzle.\n");
    }
}

void resolverDesdeEstadoRecArchivo(Pila torres[], int disco, int destino, int *contador, FILE *salida) {
    if (disco <= 0) {
        return;
    }

    int origen = buscarTorreDisco(torres, disco);

    if (origen == -1) {
        printf("Error: no se encontro el disco %d.\n", disco);
        fprintf(salida, "Error: no se encontro el disco %d.\n", disco);
        return;
    }

    if (origen == destino) {
        resolverDesdeEstadoRecArchivo(torres, disco - 1, destino, contador, salida);
    } else {
        int auxiliar = obtenerTorreAuxiliar(origen, destino);

        resolverDesdeEstadoRecArchivo(torres, disco - 1, auxiliar, contador, salida);

        int numeroMovimiento = *contador + 1;
        char nombreOrigen = torres[origen].nombre;
        char nombreDestino = torres[destino].nombre;

        printf("%d) ", numeroMovimiento);
        int discoMovido = moverDisco(torres, nombreOrigen, nombreDestino);

        if (discoMovido != 0) {
            (*contador)++;

            fprintf(salida, "%d) Mover disco %d de %c a %c\n",
                    *contador,
                    discoMovido,
                    nombreOrigen,
                    nombreDestino);
        } else {
            printf("Error al intentar resolver automaticamente.\n");
            fprintf(salida, "Error al intentar resolver automaticamente.\n");
            return;
        }

        resolverDesdeEstadoRecArchivo(torres, disco - 1, destino, contador, salida);
    }
}

void resolverEstadoDesdeArchivoConSalida(const char *nombreEntrada, const char *nombreSalida) {
    FILE *archivo = fopen(nombreEntrada, "r");

    if (archivo == NULL) {
        printf("No se pudo abrir el archivo %s\n", nombreEntrada);
        return;
    }

    FILE *salida = fopen(nombreSalida, "w");

    if (salida == NULL) {
        printf("No se pudo crear el archivo %s\n", nombreSalida);
        fclose(archivo);
        return;
    }

    Pila torres[3];
    int cantidadDiscos;
    int contador = 0;
    int estadoValido = 1;
    int usados[MAX_DISCOS + 1] = {0};
    char linea[100];

    fscanf(archivo, "%d", &cantidadDiscos);
    fgets(linea, sizeof(linea), archivo);

    if (cantidadDiscos < 1 || cantidadDiscos > MAX_DISCOS) {
        printf("Cantidad de discos invalida en el archivo.\n");
        fprintf(salida, "Cantidad de discos invalida en el archivo.\n");
        fclose(archivo);
        fclose(salida);
        return;
    }

    inicializarPila(&torres[0], 'A');
    inicializarPila(&torres[1], 'B');
    inicializarPila(&torres[2], 'C');

    for (int i = 0; i < 3; i++) {
        if (fgets(linea, sizeof(linea), archivo) == NULL) {
            estadoValido = 0;
            break;
        }

        leerTorreDesdeLinea(&torres[i], linea, cantidadDiscos, usados, &estadoValido);
    }

    fclose(archivo);

    for (int i = 1; i <= cantidadDiscos; i++) {
        if (usados[i] == 0) {
            estadoValido = 0;
        }
    }

    if (!estadoValido) {
        printf("\nEl estado inicial del archivo no es valido.\n");
        fprintf(salida, "El estado inicial del archivo no es valido.\n");

        fclose(salida);
        return;
    }

    printf("\n===== RESOLVER ESTADO DESDE ARCHIVO =====\n");
    printf("Archivo de entrada: %s\n", nombreEntrada);
    printf("Archivo de salida: %s\n", nombreSalida);
    printf("Cantidad de discos: %d\n", cantidadDiscos);

    fprintf(salida, "===== SOLUCION TORRES DE HANOI =====\n");
    fprintf(salida, "Archivo de entrada: %s\n", nombreEntrada);
    fprintf(salida, "Cantidad de discos: %d\n\n", cantidadDiscos);
    fprintf(salida, "Pasos para llevar todos los discos a la Torre C:\n");

    printf("\nEstado inicial:\n");
    mostrarTorres(torres, cantidadDiscos);

    printf("\nPasos para llevar todos los discos a la Torre C:\n");

    resolverDesdeEstadoRecArchivo(torres, cantidadDiscos, 2, &contador, salida);

    printf("\nEstado final:\n");
    mostrarTorres(torres, cantidadDiscos);

    if (juegoTerminado(torres, cantidadDiscos)) {
        printf("\nResultado: puzzle resuelto correctamente.\n");
        printf("Cantidad de movimientos realizados: %d\n", contador);
        printf("La solucion fue guardada en %s\n", nombreSalida);

        fprintf(salida, "\nResultado: puzzle resuelto correctamente.\n");
        fprintf(salida, "Cantidad de movimientos realizados: %d\n", contador);
    } else {
        printf("\nResultado: no se logro resolver el puzzle.\n");
        fprintf(salida, "\nResultado: no se logro resolver el puzzle.\n");
    }

    fclose(salida);
}
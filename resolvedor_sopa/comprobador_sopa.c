#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "sopa.h"

typedef struct NodoComprobacion {
    char palabra[MAX_LARGO_PALABRA];
    int fila;
    int columna;
    char direccion[3];
    struct NodoComprobacion *siguiente;
} NodoComprobacion;

static void limpiarPalabraComp(char destino[], const char origen[]) {
    int j = 0;

    for (int i = 0; origen[i] != '\0' && j < MAX_LARGO_PALABRA - 1; i++) {
        if (!isspace((unsigned char)origen[i])) {
            destino[j] = (char)tolower((unsigned char)origen[i]);
            j++;
        }
    }

    destino[j] = '\0';
}

static void limpiarDireccionComp(char destino[], const char origen[]) {
    int j = 0;

    for (int i = 0; origen[i] != '\0' && j < 2; i++) {
        if (!isspace((unsigned char)origen[i])) {
            destino[j] = (char)toupper((unsigned char)origen[i]);
            j++;
        }
    }

    destino[j] = '\0';
}

static void agregarComprobacion(NodoComprobacion **lista, const char *palabra) {
    NodoComprobacion *nuevo = (NodoComprobacion *)malloc(sizeof(NodoComprobacion));

    if (nuevo == NULL) {
        printf("Error: no se pudo reservar memoria para la comprobacion.\n");
        return;
    }

    strncpy(nuevo->palabra, palabra, MAX_LARGO_PALABRA - 1);
    nuevo->palabra[MAX_LARGO_PALABRA - 1] = '\0';

    nuevo->fila = -1;
    nuevo->columna = -1;
    strcpy(nuevo->direccion, "-");
    nuevo->siguiente = NULL;

    if (*lista == NULL) {
        *lista = nuevo;
    } else {
        NodoComprobacion *actual = *lista;

        while (actual->siguiente != NULL) {
            actual = actual->siguiente;
        }

        actual->siguiente = nuevo;
    }
}

static void liberarComprobaciones(NodoComprobacion *lista) {
    NodoComprobacion *actual = lista;

    while (actual != NULL) {
        NodoComprobacion *temp = actual;
        actual = actual->siguiente;
        free(temp);
    }
}

static int obtenerDeltaDireccionComp(const char *direccion, int *df, int *dc) {
    if (strcmp(direccion, "N") == 0) {
        *df = -1;
        *dc = 0;
        return 1;
    }

    if (strcmp(direccion, "S") == 0) {
        *df = 1;
        *dc = 0;
        return 1;
    }

    if (strcmp(direccion, "E") == 0) {
        *df = 0;
        *dc = 1;
        return 1;
    }

    if (strcmp(direccion, "O") == 0) {
        *df = 0;
        *dc = -1;
        return 1;
    }

    if (strcmp(direccion, "NE") == 0) {
        *df = -1;
        *dc = 1;
        return 1;
    }

    if (strcmp(direccion, "NO") == 0) {
        *df = -1;
        *dc = -1;
        return 1;
    }

    if (strcmp(direccion, "SE") == 0) {
        *df = 1;
        *dc = 1;
        return 1;
    }

    if (strcmp(direccion, "SO") == 0) {
        *df = 1;
        *dc = -1;
        return 1;
    }

    return 0;
}

static int verificarPalabraEnPosicion(SopaLetras *sopa, NodoComprobacion *dato) {
    int df;
    int dc;

    if (!obtenerDeltaDireccionComp(dato->direccion, &df, &dc)) {
        return 0;
    }

    int fila = dato->fila - 1;
    int columna = dato->columna - 1;
    int largo = (int)strlen(dato->palabra);

    if (fila < 0 || fila >= sopa->tamano || columna < 0 || columna >= sopa->tamano) {
        return 0;
    }

    for (int i = 0; i < largo; i++) {
        int nuevaFila = fila + i * df;
        int nuevaColumna = columna + i * dc;

        if (nuevaFila < 0 || nuevaFila >= sopa->tamano ||
            nuevaColumna < 0 || nuevaColumna >= sopa->tamano) {
            return 0;
        }

        if (sopa->matriz[nuevaFila][nuevaColumna] != dato->palabra[i]) {
            return 0;
        }
    }

    return 1;
}

static int leerMatrizComprobador(FILE *archivo, SopaLetras *sopa) {
    char linea[1024];

    for (int fila = 0; fila < sopa->tamano; fila++) {
        if (fgets(linea, sizeof(linea), archivo) == NULL) {
            printf("Error: faltan filas en la matriz.\n");
            return 0;
        }

        int columna = 0;
        char copia[1024];

        strcpy(copia, linea);

        char *token = strtok(copia, ";\n\r ");

        while (token != NULL && columna < sopa->tamano) {
            char letraLimpia[MAX_LARGO_PALABRA];

            limpiarPalabraComp(letraLimpia, token);

            if (strlen(letraLimpia) > 0) {
                sopa->matriz[fila][columna] = letraLimpia[0];
                columna++;
            }

            token = strtok(NULL, ";\n\r ");
        }

        if (columna < sopa->tamano) {
            columna = 0;

            for (int i = 0; linea[i] != '\0' && columna < sopa->tamano; i++) {
                if (isalpha((unsigned char)linea[i])) {
                    sopa->matriz[fila][columna] = (char)tolower((unsigned char)linea[i]);
                    columna++;
                }
            }
        }

        if (columna != sopa->tamano) {
            printf("Error: la fila %d no tiene %d letras.\n", fila + 1, sopa->tamano);
            return 0;
        }
    }

    return 1;
}

static void imprimirMatrizComprobador(SopaLetras *sopa) {
    printf("\n===== SOPA DE LETRAS =====\n");

    for (int i = 0; i < sopa->tamano; i++) {
        for (int j = 0; j < sopa->tamano; j++) {
            printf("%c", sopa->matriz[i][j]);

            if (j < sopa->tamano - 1) {
                printf(";");
            }
        }

        printf("\n");
    }
}

void comprobarSopaDesdeArchivo(const char *nombreEntrada, const char *nombreSalida) {
    FILE *archivo = fopen(nombreEntrada, "r");

    if (archivo == NULL) {
        printf("Error: no se pudo abrir el archivo %s\n", nombreEntrada);
        return;
    }

    SopaLetras sopa;
    NodoComprobacion *lista = NULL;
    NodoComprobacion *actual = NULL;

    char lineaPalabras[1024];
    char lineaPosiciones[1024];

    int total = 0;
    int correctas = 0;
    int incorrectas = 0;
    int formatoValido = 1;

    sopa.palabras = NULL;
    sopa.grafo = NULL;

    if (fscanf(archivo, "%d", &sopa.tamano) != 1) {
        printf("Error: no se pudo leer el tamano de la sopa.\n");
        fclose(archivo);
        return;
    }

    if (sopa.tamano < 1 || sopa.tamano > MAX_TAMANO_SOPA) {
        printf("Error: el tamano debe estar entre 1 y %d.\n", MAX_TAMANO_SOPA);
        fclose(archivo);
        return;
    }

    fgets(lineaPalabras, sizeof(lineaPalabras), archivo);

    if (fgets(lineaPalabras, sizeof(lineaPalabras), archivo) == NULL) {
        printf("Error: no se pudo leer la linea de palabras.\n");
        fclose(archivo);
        return;
    }

    if (fgets(lineaPosiciones, sizeof(lineaPosiciones), archivo) == NULL) {
        printf("Error: no se pudo leer la linea de posiciones.\n");
        fclose(archivo);
        return;
    }

    char *token = strtok(lineaPalabras, ";,\n\r");

    while (token != NULL) {
        char palabraLimpia[MAX_LARGO_PALABRA];

        limpiarPalabraComp(palabraLimpia, token);

        if (strlen(palabraLimpia) > 0) {
            agregarComprobacion(&lista, palabraLimpia);
        }

        token = strtok(NULL, ";,\n\r");
    }

    actual = lista;
    token = strtok(lineaPosiciones, ";\n\r");

    while (token != NULL && actual != NULL) {
        int fila;
        int columna;
        char direccionTemp[10];
        char direccionLimpia[3];

        if (sscanf(token, " %d , %d , %9s", &fila, &columna, direccionTemp) != 3) {
            formatoValido = 0;
            break;
        }

        limpiarDireccionComp(direccionLimpia, direccionTemp);

        actual->fila = fila;
        actual->columna = columna;
        strncpy(actual->direccion, direccionLimpia, 2);
        actual->direccion[2] = '\0';

        actual = actual->siguiente;
        token = strtok(NULL, ";\n\r");
    }

    if (actual != NULL || token != NULL) {
        formatoValido = 0;
    }

    if (!formatoValido) {
        printf("Error: la cantidad de palabras no coincide con la cantidad de posiciones o el formato es incorrecto.\n");
        liberarComprobaciones(lista);
        fclose(archivo);
        return;
    }

    if (!leerMatrizComprobador(archivo, &sopa)) {
        liberarComprobaciones(lista);
        fclose(archivo);
        return;
    }

    fclose(archivo);

    FILE *salida = fopen(nombreSalida, "w");

    if (salida == NULL) {
        printf("Error: no se pudo crear el archivo %s\n", nombreSalida);
        liberarComprobaciones(lista);
        return;
    }

    printf("\n===== COMPROBADOR DE SOPA DE LETRAS =====\n");
    printf("Archivo de entrada: %s\n", nombreEntrada);
    printf("Archivo de salida: %s\n", nombreSalida);
    printf("Tamano: %d x %d\n", sopa.tamano, sopa.tamano);

    fprintf(salida, "===== COMPROBACION SOPA DE LETRAS =====\n");
    fprintf(salida, "Archivo de entrada: %s\n", nombreEntrada);
    fprintf(salida, "Formato: palabra;estado;fila;columna;direccion\n\n");

    imprimirMatrizComprobador(&sopa);

    printf("\n===== RESULTADOS DE COMPROBACION =====\n");

    actual = lista;

    while (actual != NULL) {
        total++;

        if (verificarPalabraEnPosicion(&sopa, actual)) {
            printf("Palabra '%s': correcta en (%d,%d) direccion %s\n",
                   actual->palabra,
                   actual->fila,
                   actual->columna,
                   actual->direccion);

            fprintf(salida, "%s;CORRECTA;%d;%d;%s\n",
                    actual->palabra,
                    actual->fila,
                    actual->columna,
                    actual->direccion);

            correctas++;
        } else {
            printf("Palabra '%s': incorrecta en (%d,%d) direccion %s\n",
                   actual->palabra,
                   actual->fila,
                   actual->columna,
                   actual->direccion);

            fprintf(salida, "%s;INCORRECTA;%d;%d;%s\n",
                    actual->palabra,
                    actual->fila,
                    actual->columna,
                    actual->direccion);

            incorrectas++;
        }

        actual = actual->siguiente;
    }

    printf("\nResumen:\n");
    printf("Total revisadas: %d\n", total);
    printf("Correctas: %d\n", correctas);
    printf("Incorrectas: %d\n", incorrectas);

    fprintf(salida, "\nResumen:\n");
    fprintf(salida, "Total revisadas: %d\n", total);
    fprintf(salida, "Correctas: %d\n", correctas);
    fprintf(salida, "Incorrectas: %d\n", incorrectas);

    if (incorrectas == 0) {
        printf("\nResultado final: la sopa fue comprobada correctamente.\n");
        fprintf(salida, "\nResultado final: la sopa fue comprobada correctamente.\n");
    } else {
        printf("\nResultado final: la sopa contiene errores en las posiciones indicadas.\n");
        fprintf(salida, "\nResultado final: la sopa contiene errores en las posiciones indicadas.\n");
    }

    fclose(salida);
    liberarComprobaciones(lista);

    printf("\nComprobacion finalizada. Resultados guardados en %s\n", nombreSalida);
}
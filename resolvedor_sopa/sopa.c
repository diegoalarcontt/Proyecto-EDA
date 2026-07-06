#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "sopa.h"

int obtenerIndice(int fila, int columna, int tamano) {
    return fila * tamano + columna;
}

void limpiarToken(char destino[], const char origen[]) {
    int j = 0;

    for (int i = 0; origen[i] != '\0'; i++) {
        if (!isspace((unsigned char)origen[i])) {
            destino[j] = (char)tolower((unsigned char)origen[i]);
            j++;
        }
    }

    destino[j] = '\0';
}

void agregarPalabra(NodoPalabra **lista, const char *palabra) {
    NodoPalabra *nuevo = (NodoPalabra *)malloc(sizeof(NodoPalabra));

    if (nuevo == NULL) {
        printf("Error: no se pudo reservar memoria para una palabra.\n");
        return;
    }

    strncpy(nuevo->palabra, palabra, MAX_LARGO_PALABRA - 1);
    nuevo->palabra[MAX_LARGO_PALABRA - 1] = '\0';
    nuevo->siguiente = NULL;

    if (*lista == NULL) {
        *lista = nuevo;
    } else {
        NodoPalabra *actual = *lista;

        while (actual->siguiente != NULL) {
            actual = actual->siguiente;
        }

        actual->siguiente = nuevo;
    }
}

void liberarPalabras(NodoPalabra *lista) {
    NodoPalabra *actual = lista;

    while (actual != NULL) {
        NodoPalabra *temp = actual;
        actual = actual->siguiente;
        free(temp);
    }
}

GrafoSopa *crearGrafoSopa(int cantidadVertices) {
    GrafoSopa *grafo = (GrafoSopa *)malloc(sizeof(GrafoSopa));

    if (grafo == NULL) {
        printf("Error: no se pudo reservar memoria para el grafo.\n");
        return NULL;
    }

    grafo->cantidadVertices = cantidadVertices;
    grafo->ady = (NodoAdyacente **)calloc((size_t)cantidadVertices, sizeof(NodoAdyacente *));

    if (grafo->ady == NULL) {
        printf("Error: no se pudo reservar memoria para las listas de adyacencia.\n");
        free(grafo);
        return NULL;
    }

    return grafo;
}

void agregarArista(GrafoSopa *grafo, int origen, int destino, const char *direccion) {
    NodoAdyacente *nuevo = (NodoAdyacente *)malloc(sizeof(NodoAdyacente));

    if (nuevo == NULL) {
        printf("Error: no se pudo reservar memoria para una arista.\n");
        return;
    }

    nuevo->destino = destino;

    strncpy(nuevo->direccion, direccion, 2);
    nuevo->direccion[2] = '\0';

    nuevo->siguiente = grafo->ady[origen];
    grafo->ady[origen] = nuevo;
}

void construirGrafoSopa(SopaLetras *sopa) {
    int df[8] = {-1, 1, 0, 0, -1, -1, 1, 1};
    int dc[8] = {0, 0, 1, -1, 1, -1, 1, -1};
    char direcciones[8][3] = {"N", "S", "E", "O", "NE", "NO", "SE", "SO"};

    int n = sopa->tamano;
    int total = n * n;

    sopa->grafo = crearGrafoSopa(total);

    if (sopa->grafo == NULL) {
        return;
    }

    for (int fila = 0; fila < n; fila++) {
        for (int columna = 0; columna < n; columna++) {
            int origen = obtenerIndice(fila, columna, n);

            for (int d = 0; d < 8; d++) {
                int nuevaFila = fila + df[d];
                int nuevaColumna = columna + dc[d];

                if (nuevaFila >= 0 && nuevaFila < n &&
                    nuevaColumna >= 0 && nuevaColumna < n) {
                    int destino = obtenerIndice(nuevaFila, nuevaColumna, n);
                    agregarArista(sopa->grafo, origen, destino, direcciones[d]);
                }
            }
        }
    }
}

void liberarGrafoSopa(GrafoSopa *grafo) {
    if (grafo == NULL) {
        return;
    }

    for (int i = 0; i < grafo->cantidadVertices; i++) {
        NodoAdyacente *actual = grafo->ady[i];

        while (actual != NULL) {
            NodoAdyacente *temp = actual;
            actual = actual->siguiente;
            free(temp);
        }
    }

    free(grafo->ady);
    free(grafo);
}

int obtenerDeltaDireccion(const char *direccion, int *df, int *dc) {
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

int coincideEnDireccion(SopaLetras *sopa, const char *palabra, int fila, int columna, int df, int dc) {
    int n = sopa->tamano;
    int largo = (int)strlen(palabra);

    for (int i = 0; i < largo; i++) {
        int nuevaFila = fila + i * df;
        int nuevaColumna = columna + i * dc;

        if (nuevaFila < 0 || nuevaFila >= n ||
            nuevaColumna < 0 || nuevaColumna >= n) {
            return 0;
        }

        if (sopa->matriz[nuevaFila][nuevaColumna] != palabra[i]) {
            return 0;
        }
    }

    return 1;
}

Resultado buscarPalabra(SopaLetras *sopa, const char *palabra) {
    Resultado resultado;
    int n = sopa->tamano;
    int largo = (int)strlen(palabra);

    strcpy(resultado.palabra, palabra);
    resultado.encontrada = 0;
    resultado.filaInicio = -1;
    resultado.columnaInicio = -1;
    resultado.filaFin = -1;
    resultado.columnaFin = -1;
    strcpy(resultado.direccion, "-");

    for (int fila = 0; fila < n; fila++) {
        for (int columna = 0; columna < n; columna++) {
            if (sopa->matriz[fila][columna] != palabra[0]) {
                continue;
            }

            if (largo == 1) {
                resultado.encontrada = 1;
                resultado.filaInicio = fila;
                resultado.columnaInicio = columna;
                resultado.filaFin = fila;
                resultado.columnaFin = columna;
                strcpy(resultado.direccion, "X");
                return resultado;
            }

            int indice = obtenerIndice(fila, columna, n);
            NodoAdyacente *actual = sopa->grafo->ady[indice];

            while (actual != NULL) {
                int df;
                int dc;

                if (obtenerDeltaDireccion(actual->direccion, &df, &dc)) {
                    if (coincideEnDireccion(sopa, palabra, fila, columna, df, dc)) {
                        resultado.encontrada = 1;
                        resultado.filaInicio = fila;
                        resultado.columnaInicio = columna;
                        resultado.filaFin = fila + (largo - 1) * df;
                        resultado.columnaFin = columna + (largo - 1) * dc;
                        strcpy(resultado.direccion, actual->direccion);
                        return resultado;
                    }
                }

                actual = actual->siguiente;
            }
        }
    }

    return resultado;
}

void imprimirMatriz(SopaLetras *sopa) {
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

void imprimirResultado(Resultado resultado, FILE *salida) {
    if (resultado.encontrada) {
        printf("Palabra '%s' encontrada: inicio (%d,%d), fin (%d,%d), direccion %s\n",
               resultado.palabra,
               resultado.filaInicio + 1,
               resultado.columnaInicio + 1,
               resultado.filaFin + 1,
               resultado.columnaFin + 1,
               resultado.direccion);

        fprintf(salida, "%s;%d,%d;%d,%d;%s\n",
                resultado.palabra,
                resultado.filaInicio + 1,
                resultado.columnaInicio + 1,
                resultado.filaFin + 1,
                resultado.columnaFin + 1,
                resultado.direccion);
    } else {
        printf("Palabra '%s' no encontrada.\n", resultado.palabra);
        fprintf(salida, "%s;NO_ENCONTRADA\n", resultado.palabra);
    }
}

int leerSopaDesdeArchivo(const char *nombreArchivo, SopaLetras *sopa) {
    FILE *archivo = fopen(nombreArchivo, "r");

    if (archivo == NULL) {
        printf("Error: no se pudo abrir el archivo %s\n", nombreArchivo);
        return 0;
    }

    sopa->palabras = NULL;
    sopa->grafo = NULL;

    if (fscanf(archivo, "%d", &sopa->tamano) != 1) {
        printf("Error: no se pudo leer el tamano de la sopa.\n");
        fclose(archivo);
        return 0;
    }

    if (sopa->tamano < 1 || sopa->tamano > MAX_TAMANO_SOPA) {
        printf("Error: el tamano debe estar entre 1 y %d.\n", MAX_TAMANO_SOPA);
        fclose(archivo);
        return 0;
    }

    char linea[1024];

    fgets(linea, sizeof(linea), archivo);

    if (fgets(linea, sizeof(linea), archivo) == NULL) {
        printf("Error: no se pudo leer la linea de palabras.\n");
        fclose(archivo);
        return 0;
    }

    char *token = strtok(linea, ";,\n\r");

    while (token != NULL) {
        char palabraLimpia[MAX_LARGO_PALABRA];

        limpiarToken(palabraLimpia, token);

        if (strlen(palabraLimpia) > 0) {
            agregarPalabra(&sopa->palabras, palabraLimpia);
        }

        token = strtok(NULL, ";,\n\r");
    }

    for (int fila = 0; fila < sopa->tamano; fila++) {
        if (fgets(linea, sizeof(linea), archivo) == NULL) {
            printf("Error: faltan filas en la matriz.\n");
            fclose(archivo);
            return 0;
        }

        int columna = 0;
        char copia[1024];

        strcpy(copia, linea);

        token = strtok(copia, ";\n\r ");

        while (token != NULL && columna < sopa->tamano) {
            char letraLimpia[MAX_LARGO_PALABRA];

            limpiarToken(letraLimpia, token);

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
            fclose(archivo);
            return 0;
        }
    }

    fclose(archivo);
    return 1;
}

void liberarSopa(SopaLetras *sopa) {
    liberarPalabras(sopa->palabras);
    liberarGrafoSopa(sopa->grafo);

    sopa->palabras = NULL;
    sopa->grafo = NULL;
}

void resolverSopaDesdeArchivo(const char *nombreEntrada, const char *nombreSalida) {
    SopaLetras sopa;

    if (!leerSopaDesdeArchivo(nombreEntrada, &sopa)) {
        return;
    }

    construirGrafoSopa(&sopa);

    if (sopa.grafo == NULL) {
        liberarSopa(&sopa);
        return;
    }

    FILE *salida = fopen(nombreSalida, "w");

    if (salida == NULL) {
        printf("Error: no se pudo crear el archivo de salida %s\n", nombreSalida);
        liberarSopa(&sopa);
        return;
    }

    printf("\n===== RESOLVEDOR DE SOPA DE LETRAS =====\n");
    printf("Archivo de entrada: %s\n", nombreEntrada);
    printf("Archivo de salida: %s\n", nombreSalida);
    printf("Tamano: %d x %d\n", sopa.tamano, sopa.tamano);

    fprintf(salida, "===== RESULTADOS SOPA DE LETRAS =====\n");
    fprintf(salida, "Archivo de entrada: %s\n", nombreEntrada);
    fprintf(salida, "Formato: palabra;inicio;fin;direccion\n\n");

    imprimirMatriz(&sopa);

    printf("\n===== RESULTADOS =====\n");

    NodoPalabra *actual = sopa.palabras;

    while (actual != NULL) {
        Resultado resultado = buscarPalabra(&sopa, actual->palabra);
        imprimirResultado(resultado, salida);
        actual = actual->siguiente;
    }

    fclose(salida);
    liberarSopa(&sopa);

    printf("\nBusqueda finalizada. Resultados guardados en %s\n", nombreSalida);
}
#ifndef COMPROBADOR_SUDOKU_H
#define COMPROBADOR_SUDOKU_H

#include "sudoku.h"

int tablero_esta_completo(Tablero *tablero);
int valores_en_rango(Tablero *tablero);
void comprobar_sudoku_desde_archivo(char *nombre_archivo, int tamano);

#endif
# Proyecto Final ELO320 - Resolvedor y Comprobador de Puzzles

Integrantes:
- Diego Alarcón
- Ivan Navarro
- Davor Seguel

## Descripción

Este proyecto implementa en lenguaje C un sistema capaz de resolver y comprobar tres tipos de puzzles:

- Sudoku
- Sopa de Letras
- Torres de Hanoi

Cada módulo posee un resolvedor y un comprobador, utilizando estructuras de datos vistas en el curso, como pilas, listas enlazadas, grafos, arreglos de structs y algoritmos como recursividad, backtracking y Merge Sort.

## Compilación

### Torres de Hanoi

```bash
cd Hanoi
gcc main.c hanoi.c historial.c estadisticas.c comprobador_hanoi.c -o hanoi
./hanoi
#include "matriz.h"

//Nota: asumimos que el usuario, si quiere el elemento de la fila 1 y columna 1 introduce 1 1, y no 0 0
float obtenerElemento(int fila, int columna, matriz *M) {
    int x;

    if (M != 0) {
        //if ((fila < 0 || fila > M->filas) || (columna < 0 || columna > M->columnas)) { | en base a la nota de la línea 3, ni fila ni columna pueden ser 0. Los paréntesis eliminados no son necesarios, pero tampoco un error
        if (fila <= 0 || fila > M->filas || columna <= 0 || columna > M->columnas) {
            printf("Ese elemento no existe\n");
            return 0;
        }
        //x = *((M->datos) + fila * M->columnas + columna); | en base a la nota de la línea 3, hay que restar 1 a los índices
        x = *((M->datos) + (fila-1) * (M->columnas) + columna-1);
        return x;
    } else
        printf("La matriz no existe\n");
}

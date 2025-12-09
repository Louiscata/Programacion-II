#ifndef MATRIZ_H
#define MATRIZ_H
#include <stdlib.h>
#include <stdio.h>

typedef void* MATRIZ;

//reserva memoria para la matriz A de tamanho tam e inicializa todos sus valores a long aleatorios
void crearMatriz(MATRIZ* A,int tam);

//realiza la suma de las matrices A y B y almacena el resultado en S. Devuelve el tiempo que conlleva la operación
long double sumarMatrices(MATRIZ A,MATRIZ B,MATRIZ* S);

//realiza el producto de las matrices A y B y almacena el resultado en P. Devuelve el tiempo que conlleva la operación
long double productoMatrices(MATRIZ A,MATRIZ B,MATRIZ* P);

//libera la memoria de la matriz A
void destruirMatriz(MATRIZ* A);

//imprime la matriz A
void imprimirMatriz(MATRIZ A);

#endif /* MATRIZ_H */
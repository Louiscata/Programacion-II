#include <stdlib.h>
#include <stdio.h>

/*Se vuelve a definir el tipo de datos que contiene el vector*/
typedef float TELEMENTO;

/*Implementacion del TAD vectorD */
typedef struct {
    TELEMENTO *datos; /*valores del vector*/
    short tam;        /*tamanho del vector*/
} STVECTOR;           /*definicion del tipo de datos estructura*/
typedef STVECTOR* vectorD; /*puntero a estructura*/

/*Funciones de manipulacion de datos */
/*Funcion crear: asigna memoria y devuelve la asignacion al vector*/
void crear(vectorD *v, short longitud) {
    short i;
    *v = (vectorD) malloc(sizeof (STVECTOR));
    (*v)->datos = (TELEMENTO*) malloc(longitud * sizeof (TELEMENTO));
    (*v)->tam = longitud;
    for (i = 0; i < longitud; i++)
        /*Inicializacion a 0 de las componentes del vector*/
        *((*v)->datos + i) = 0;
}

/*Funcion asignar: Asigna un valor a una posicion del vector*/
void asignar (vectorD *v, short posicion, TELEMENTO valor) {
    printf("vector(%d) = %f\n",posicion,valor);
    *((*v)->datos + posicion) = valor;
}

void liberar(vectorD *v){
    if (v != NULL){
        free((*v)->datos);
        free(*v);
        v = NULL;
        printf("Vector eliminado\n");
    }
    else
        printf("El vector no existe\n");
}
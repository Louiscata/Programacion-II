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
    if (longitud > 0){
        short i;
        *v = (vectorD) malloc(sizeof (STVECTOR));
        (*v)->datos = (TELEMENTO*) malloc(longitud * sizeof (TELEMENTO));
        (*v)->tam = longitud;
        for (i = 0; i < longitud; i++)
            /*Inicializacion a 0 de las componentes del vector*/
            *((*v)->datos + i) = 0;
        if (*v == NULL)
            fprintf(stderr,"El vector no se pudo crear correctamente\n");
    }
    else{
        fprintf(stderr,"Se ha introducido una longitud negativa\n");
        *v = NULL;
    }
}

/*Funcion asignar: Asigna un valor a una posicion del vector*/
void asignar (vectorD *v, short posicion, TELEMENTO valor) {
    if (*v != NULL && posicion >= 0){
        *((*v)->datos + posicion) = valor;
    }
    else if (*v == NULL)
        fprintf(stderr,"El vector no existe\n");
    else
        fprintf(stderr,"Se ha introducido una posicion negativa\n");
}

void liberar(vectorD *v){
    if (*v != NULL){
        free((*v)->datos);
        free(*v);
        *v = NULL;
    }
    else
        fprintf(stderr,"\nEl vector no existe\n");
}

TELEMENTO recuperar(vectorD v, short posicion){
    if (v != NULL && posicion >= 0){
        TELEMENTO x;

        x = *(v->datos + posicion);
        return(x);
    }
    else if (v == NULL){
        fprintf(stderr,"El vector no existe\n");
        return(0);
    }
    else{
        fprintf(stderr,"Se ha introducido una posicion negativa\n");
        return(0);
    }
}

short longitudVector(vectorD v){
    if (v != NULL){
        short lon;

        lon = v->tam;
        return(lon);
    }
    else{
        fprintf(stderr,"\nEl vector no existe\n");
        return(0);
    }
}
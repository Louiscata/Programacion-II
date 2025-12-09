#include <stdio.h>
#include <stdlib.h>
#include "vectordinamico.h"

/*Nota: puesto que no estaba claro si la función sumaEscalar debía modificar el vector original o crear uno
 *nuevo, he optado por la segunda, ya que parece lo más lógico. Debido a esto he añadido las opciones
 *e) y f) al main(), ya que si no no se podían ver los valores sumados ni destruir el nuevo vector*/

/*Imprime un vector tipo vectorD*/
void imprimir(vectorD v){
    short pos,lon;
    float elemento;
    
    printf("\nSe va a imprimir el vector\n");
    lon = longitudVector(v);
    for(pos=0;pos<lon;pos++){
        elemento = recuperar(v,pos);
        printf("%f ",elemento);
    }
    printf("\n");
}

/*Crea y devuelve un vector tipo vectorD que contiene el resultado de sumarle el escalar al vector original*/
vectorD sumaEscalar(vectorD v,TELEMENTO escalar){
    vectorD vsum=NULL;
    short pos,lon;
    
    lon = longitudVector(v);
    crear(&vsum,lon);
    
    for(pos=0;pos<lon;pos++){
        asignar(&vsum,pos,recuperar(v,pos) + escalar);
    }
    
    return(vsum);
}

int main(int argc, char** argv) {
    vectorD vector=NULL,vectorSum=NULL; /*declaramos los vectores*/
    short i,longitud; /*variables tamanho y recorrido*/
    TELEMENTO valor; /*valor a introducir en el vector*/
    char opcion; /*variable del menu*/

    do {
        printf("\n---------------------");
        printf("\na) Crear vector v");
        printf("\nb) Destruir vector v");
        printf("\nc) Imprimir vector v");
        printf("\nd) Sumar un escalar a cada elemento del vector v");
        printf("\ne) Imprimir vector suma vsum");
        printf("\nf) Destruir vector suma vsum");       
        printf("\ns) Salir");
        printf("\n---------------------\n");
        printf("\nOpcion: ");
        scanf(" %c", &opcion); //OJO: espacio antes de %c para vaciar buffer del teclado
        switch (opcion) {
            case 'a': /*Crear vector v*/
                printf ("Creando vector...\n");
                    if (argc > 1){
                        longitud = argc - 1;
                        crear (&vector, longitud);
                        /*Asignar valores a v*/
                        for (i = 0; i < longitud; i++) {
                            asignar(&vector, i, atof(argv[i+1]));
                        }
                }
                else{
                    printf("Debe escribir algun valor para crear el vector\n");
                    opcion = 's';
                    printf("Saliendo del programa\n");
                }
                break;
            case 'b':
                liberar(&vector);
                break;
            case 'c':
                imprimir(vector);
                break;
            case 'd':
                printf("\nIntroduzca el escalar: ");
                scanf(" %f",&valor);
                vectorSum = sumaEscalar(vector,valor);
                break;
            case 'e':
                imprimir(vectorSum);
                break;
            case 'f':
                liberar(&vectorSum);
                break;
            case 's':
                printf ("Saliendo del programa\n");
                liberar(&vector);
                liberar(&vectorSum);
                break;
            default: printf ("Opcion incorrecta\n");
        }
    }while (opcion != 's');
    
    return (EXIT_SUCCESS);
}


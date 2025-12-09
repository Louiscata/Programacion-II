
#include <stdio.h>
#include <stdlib.h>
#include "vectordinamico.h"

int main(int argc, char** argv) {
    vectorD vector; /*declaramos el vector*/
    short longitud, i; /*variables tamanho y recorrido*/
    TELEMENTO valor; /*valor a introducir en el vector*/
    char opcion; /*variable del menu*/

    do {
        printf("\n---------------------");
        printf("\na) Crear vector v");
        printf("\ns) Salir");
        printf("\n---------------------\n");
        printf("\nOpcion: ");
        scanf(" %c", &opcion); //OJO: espacio antes de %c para vaciar buffer del teclado
        switch (opcion) {
            case 'a': /*Crear vector v*/
                printf ("Longitud del vector v: ");
                scanf ("%hd", &longitud);
                crear (&vector, longitud);
                /*Asignar valores a v*/
                for (i = 0; i < longitud; i++) {
                    printf("vector(%hd): ", i);
                    scanf("%f", &valor);
                    asignar(&vector, i, valor);
                }
                break;
            case 's':
                printf ("Saliendo del programa\n");
                break;
            default: printf ("Opcion incorrecta\n");
        }
    }while (opcion != 's');
    return (EXIT_SUCCESS);
}


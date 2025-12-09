#include <stdio.h>
#include <stdlib.h>
#include "vectordinamico.h"

int main(int argc, char** argv) {
    vectorD vector; /*declaramos el vector*/
    short i,longitud; /*variables tamanho y recorrido*/
    TELEMENTO valor; /*valor a introducir en el vector*/
    char opcion; /*variable del menu*/

    do {
        printf("\n---------------------");
        printf("\na) Crear vector v");
        printf("\nb) Destruir vector v");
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
                    printf("Vector creado\n"); 
                }
                else{
                    printf("Debe escribir algún valor para crear el vector\n");
                    opcion = 's';
                    printf("Saliendo del programa\n");
                }
                break;
            case 'b':
                liberar(&vector);
                break;
            case 's':
                printf ("Saliendo del programa\n");
                break;
            default: printf ("Opcion incorrecta\n");
        }
    }while (opcion != 's');
    
    
    
    return (EXIT_SUCCESS);
}


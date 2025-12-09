#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "TAD/lista.h"
#include "TAD/cola.h"
#include "vacunodromo.h"
#ifndef MAX
#define MAX 40
#endif

int main(int argc, char** argv) {
    char opcion,nomvacunodromo[MAX];
    TVACUNODROMO vacunodromo=NULL;
    TCOLA pacientes;
    
    printf("Introduzca el nombre del vacunodromo: ");
    scanf("%s",nomvacunodromo);
    getc(stdin);
    printf("\n");
    crearCola(&pacientes);
    crear_vacunodromo(&vacunodromo,nomvacunodromo,pacientes);
    
    do{
        opcion = '0';
        printf("\n-------------------------------------------------------------------------");
        printf("\nBienvenido al menu del vacunodromo %s. Escoja una opcion:",nomvacunodromo);
        printf("\n1. Anadir nuevo paciente a la cola.");
        printf("\n2. Imprimir vacunodromo.");
        printf("\n3. Proceder a la vacunacion del paciente.");
        printf("\n4. Cerrar el vacunodromo.\n");
        printf("\nOpcion (introduzca solo el numero): ");
        scanf(" %c",&opcion);

        switch(opcion){
            case '1':
                crear_paciente(&vacunodromo);
                break;
            case '2':
                imprimir(vacunodromo);
                break;
            case '3':
                vacunar_paciente(&vacunodromo);
                break;
            case '4':
                destruir_vacunodromo(&vacunodromo);
                break;
            default:
                printf("\nEse numero no es valido.");
        }
    }while(opcion != '4');
    return (EXIT_SUCCESS);
}


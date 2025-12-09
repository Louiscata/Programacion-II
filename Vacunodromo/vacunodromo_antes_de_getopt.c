#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "TAD/lista.h"
#include "TAD/cola.h"
#ifndef MAX
#define MAX 40
#endif

typedef struct{
    char nombreVacunodromo[MAX];
    int npacientes;
    TCOLA pacientes;
}VACUNODROMO;
typedef VACUNODROMO *TVACUNODROMO;

void crear_vacunodromo(TVACUNODROMO* vacunodromo,char* nombre,TCOLA pacientes){
    if(*vacunodromo == NULL && pacientes != NULL){
        *vacunodromo=(TVACUNODROMO)malloc(sizeof(VACUNODROMO));
        strncpy((*vacunodromo)->nombreVacunodromo,nombre,MAX); //nombre debe tener 40 elementos para que funcione strcpy()
        (*vacunodromo)->npacientes = 0;
        (*vacunodromo)->pacientes = pacientes;
        crearCola(&((*vacunodromo)->pacientes));
        return;
    }
    else{ //especificar casos luego
        fprintf(stderr,"Error al crear el Vacunoromo");
        return;
    }
}

void anadir_paciente(TVACUNODROMO* vacunodromo,TIPOELEMENTOCOLA paciente){
    (*vacunodromo)->npacientes++;
    anadirElementoCola(&((*vacunodromo)->pacientes),paciente);
}

void crear_paciente(TVACUNODROMO* vacunodromo){
    int i,repe,vt;
    char nombre[MAX];
    TPOSICION posicion,posaux;
    TLISTA vacunas;
    TIPOELEMENTOLISTA vacuna,vacheck;
    TIPOELEMENTOCOLA paciente;
    
    crearLista(&vacunas);
    
    printf("\nIntroduzca el nombre del paciente: ");
    scanf("%s",nombre);
    strncpy(paciente.nombrePaciente,nombre,MAX);
                
    vt = 0;
    posicion = primeroLista(vacunas);
    printf("\nAhora debe introducir las vacunas. Cuando desee finalizar, introduzca <<fin>> en el nombre de la vacuna.\n");
    while(1){
        printf("    Nombre de la vacuna: ");
        scanf("%s",vacuna.nombreVacuna);
        
        do{
            if(strcmp(vacuna.nombreVacuna,"") == 0){
                printf("\n    No se pueden introducir nombres en blanco, Pruebe de nuevo: ");
                scanf("%s",vacuna.nombreVacuna);
            } 
        }while(strcmp(vacuna.nombreVacuna,"") == 0);
        
        do{
            if(strcmp(vacuna.nombreVacuna,"fin") == 0 && vt == 0){
                printf("\n    Debe introducir al menos una vacuna. Introduzca el nombre de nuevo: ");
                scanf("%s",vacuna.nombreVacuna);
            }
        }while(strcmp(vacuna.nombreVacuna,"fin") == 0 && vt == 0);
        printf("\n");
        
        if(strcmp(vacuna.nombreVacuna,"fin") == 0 && vt != 0)
            break;
        
        repe = 0;
        posaux = primeroLista(vacunas);
        for(i=0;i<vt;i++){
            recuperarElementoLista(&vacunas,posaux,&vacheck);
            if(strcmp(vacuna.nombreVacuna,vacheck.nombreVacuna) == 0){
                printf("    Esta vacuna esta repetida. El numero de dosis que se introduzca se sumara al almacenado.\n");
                repe++;
                break;
            }
            posaux = siguienteLista(vacunas,posaux);
        }
                  
        printf("    Dosis totales de la vacuna: ");
        scanf("%d",&(vacuna.dostot));
        vacuna.dosadm = 0;
        
        if(repe == 0){    
            insertarElementoLista(&vacunas,posicion,vacuna);
        }
        else{
            recuperarElementoLista(&vacunas,posaux,&vacheck);
            vacuna.dostot += vacheck.dostot;
            modificarElementoLista(&vacunas,posaux,vacuna);
        }
        
        posicion = siguienteLista(vacunas,posicion);
        vt++;
    }
    
    paciente.vacunas = vacunas;
    anadir_paciente(vacunodromo,paciente);
}

void destruir_paciente(TVACUNODROMO* vacunodromo){
    (*vacunodromo)->npacientes--;
    suprimirElementoCola(&((*vacunodromo)->pacientes));
}


void imprimir_paciente(TVACUNODROMO vacunodromo){
    int i,lon;
    TIPOELEMENTOCOLA paciente;
    TIPOELEMENTOLISTA vacuna;
    TPOSICION pos;
    
    consultarPrimerElementoCola(vacunodromo->pacientes,&paciente);
    pos = primeroLista(paciente.vacunas);
    lon = longitudLista(paciente.vacunas);
    
    printf("\nNombre del paciente: ");
    printf("%s",paciente.nombrePaciente);
    
    printf("\nCartilla de vacunacion: ");
    for(i=0;i<lon;i++){
        recuperarElementoLista(paciente.vacunas,pos,&vacuna);
        printf("\n    Vacuna: %s",vacuna.nombreVacuna);
        printf("\n        Dosis administradas: %d",vacuna.dosadm);
        printf("\n        Dosis totales: %d",vacuna.dostot);
        pos = siguienteLista(paciente.vacunas,pos);
    }
}

void imprimir(TVACUNODROMO vacunodromo){
    printf("\nNombre del vacunodromo: %s",vacunodromo->nombreVacunodromo);
    printf("\nNumero actual de pacientes: %d",vacunodromo->npacientes);
    printf("\n---");
    if(vacunodromo->npacientes > 0){
        printf("\nPrimer paciente");
        imprimir_paciente(vacunodromo);
    }
    else
        printf("\nNo hay pacientes en la cola");
}

void vacunar_paciente(TVACUNODROMO* vacunodromo){
    int i,lon,pacientelisto;
    TIPOELEMENTOCOLA paciente;
    TIPOELEMENTOLISTA vacuna;
    TPOSICION pos;
    
    if((*vacunodromo)->npacientes > 0){
        consultarPrimerElementoCola((*vacunodromo)->pacientes,&paciente);
        pos = primeroLista(paciente.vacunas);
        lon = longitudLista(paciente.vacunas);
        
        pacientelisto = 0;
        for(i=0;i<lon;i++){
            recuperarElementoLista(paciente.vacunas,pos,&vacuna);
            if(vacuna.dosadm < vacuna.dostot - 1)
                pacientelisto++;
            if(vacuna.dosadm < vacuna.dostot)
                vacuna.dosadm++;
            modificarElementoLista(&(paciente.vacunas),pos,vacuna);
            pos = siguienteLista(paciente.vacunas,pos);
        }

        if(pacientelisto != 0)
            anadir_paciente(vacunodromo,paciente);

        destruir_paciente(vacunodromo);
    }
    else
        fprintf(stderr,"\nNo se pudo realizar la vacunación: No hay pacientes.");
}

void destruir_vacunodromo(TVACUNODROMO* vacunodromo){
    int i;
    
    if(*vacunodromo != NULL){
        for(i=0;i<(*vacunodromo)->npacientes;i++){
            destruir_paciente(vacunodromo);
        }
        free(*vacunodromo);
        *vacunodromo = NULL;
    }
    else{
        fprintf(stderr,"El vacunodromo no existe");
        return;
    }
}


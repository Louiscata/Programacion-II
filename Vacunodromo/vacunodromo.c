#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "lista.h"
#include "cola.h"
#ifndef MAX
#define MAX 40
#endif
#ifndef MAXLIN
#define MAXLIN 200
#endif

void elimrc(char* str){
    str[strcspn(str,"\r\n")] = 0;
}

typedef struct{
    char nombreVacunodromo[MAX];
    int npacientes;
    TCOLA pacientes;
}VACUNODROMO;
typedef VACUNODROMO *TVACUNODROMO;

void crear_vacunodromo(TVACUNODROMO* vacunodromo,char* nombre){ 
    if(*vacunodromo == NULL){
        *vacunodromo=(TVACUNODROMO)malloc(sizeof(VACUNODROMO));
        strncpy((*vacunodromo)->nombreVacunodromo,nombre,MAX); //nombre debe tener 40 elementos para que funcione strcpy()
        (*vacunodromo)->npacientes = 0;
        crearCola(&((*vacunodromo)->pacientes));
        return;
    }
    else{
        fprintf(stderr,"Error al crear el Vacunoromo");
        return;
    }
}

void anadir_paciente(TVACUNODROMO* vacunodromo,TIPOELEMENTOCOLA paciente){
    if(*vacunodromo != NULL){
        (*vacunodromo)->npacientes++;
        anadirElementoCola(&((*vacunodromo)->pacientes),paciente);
    }
    else{
       fprintf(stderr,"El vacunodromo no existe");
    return;
    }
}

void crear_paciente(TVACUNODROMO* vacunodromo){
    if(*vacunodromo != NULL){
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

            if(strcmp(vacuna.nombreVacuna,"fin") == 0 && vt != 0)
                break;

            //Mejora opcional: vacunas repetidas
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
                posicion = siguienteLista(vacunas,posicion);
                vt++;
            }
            else{
                recuperarElementoLista(&vacunas,posaux,&vacheck);
                vacuna.dostot += vacheck.dostot;
                modificarElementoLista(&vacunas,posaux,vacuna);
            }
        }

        paciente.vacunas = vacunas;
        anadir_paciente(vacunodromo,paciente);
    }
    else{
       fprintf(stderr,"El vacunodromo no existe");
    return;
    }
}

void destruir_paciente(TVACUNODROMO* vacunodromo){
    if(*vacunodromo != NULL){
        (*vacunodromo)->npacientes--;
        suprimirElementoCola(&((*vacunodromo)->pacientes));
    }
    else{
       fprintf(stderr,"El vacunodromo no existe");
    return;
    }
}


void imprimir_paciente(TVACUNODROMO vacunodromo){
    if(vacunodromo != NULL){    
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
    else{
       fprintf(stderr,"El vacunodromo no existe");
    return;
    }
}

void imprimir(TVACUNODROMO vacunodromo){
    if(vacunodromo != NULL){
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
    else{
       fprintf(stderr,"El vacunodromo no existe");
    return;
    }
}

void vacunar_paciente(TVACUNODROMO* vacunodromo){
    if(*vacunodromo != NULL){
        int i,lon;
        TIPOELEMENTOCOLA paciente;
        TIPOELEMENTOLISTA vacuna;
        TPOSICION pos;

        if((*vacunodromo)->npacientes > 0){
            consultarPrimerElementoCola((*vacunodromo)->pacientes,&paciente);
            pos = primeroLista(paciente.vacunas);
            lon = longitudLista(paciente.vacunas);
            
            printf("\nVacunando a %s.\n",paciente.nombrePaciente);
            
            for(i=0;i<lon;i++){
                recuperarElementoLista(paciente.vacunas,pos,&vacuna);
                if(vacuna.dosadm < vacuna.dostot){
                    vacuna.dosadm++;
                    printf("    %s vacunado con %s.\n",paciente.nombrePaciente,vacuna.nombreVacuna);
                }
                if(vacuna.dosadm < vacuna.dostot){
                    modificarElementoLista(&(paciente.vacunas),pos,vacuna);
                    pos = siguienteLista(paciente.vacunas,pos);
                }
                else if(vacuna.dosadm == vacuna.dostot)
                    suprimirElementoLista(&(paciente.vacunas),pos);
            }

            if(longitudLista(paciente.vacunas) != 0)
                anadir_paciente(vacunodromo,paciente);

            destruir_paciente(vacunodromo);
        }
        else
            fprintf(stderr,"\nNo se pudo realizar la vacunación: No hay pacientes.");
    }
    else{
        fprintf(stderr,"El vacunodromo no existe");
        return;
    }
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

//Parte de la mejora opcional para leer los datos desde un fichero
void leer_fichero(TVACUNODROMO* vacunodromo,FILE* fpac){
    char linea[MAXLIN],*fnpac,*flvac,*fvac;
    TPOSICION fpos;
    TIPOELEMENTOLISTA fvacuna;
    TIPOELEMENTOCOLA fpaciente;
    TLISTA fvacunas;
    TCOLA fpacientes;
    crearCola(&fpacientes);
            
    fgets(linea,MAXLIN,fpac);
    do{
        crearLista(&fvacunas);
        elimrc(linea);
                
        fnpac = strtok(linea,"|");
        strncpy(fpaciente.nombrePaciente,fnpac,MAX);
        flvac = strtok(NULL,"|");

        fvac = strtok(flvac,";");
        fpos = primeroLista(fvacunas);
        do{
            strncpy(fvacuna.nombreVacuna,fvac,MAX);
            fvac = strtok(NULL,";");
            fvacuna.dostot = atoi(fvac);
            fvacuna.dosadm = 0;
            insertarElementoLista(&fvacunas,fpos,fvacuna);
            fpos = siguienteLista(fvacunas,fpos);
            fvac = strtok(NULL,";");
        }while(fvac != NULL);
        
        fpaciente.vacunas = fvacunas;
        anadir_paciente(vacunodromo,fpaciente);
        fvacunas = NULL;
    }while(fgets(linea,MAXLIN,fpac));
}
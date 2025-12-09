#ifndef VACUNODROMO_H
#define VACUNODROMO_H
#include "TAD/cola.h"
#ifndef MAX
#define MAX 40
#endif

typedef struct{
    char nombreVacunodromo[MAX];
    int npac;
    TCOLA pacientes;
}VACUNODROMO;
typedef VACUNODROMO *TVACUNODROMO;

/*Reserva memoria para [vacunodromo] y crea un vacunódromo vacío con el nombre [nombre] (y con 0 pacientes)*/
void crear_vacunodromo(TVACUNODROMO* vacunodromo,char* nombre);

/*Crea y anade un paciente a la cola del vacunodromo [vacunodromo]*/
void crear_paciente(TVACUNODROMO* vacunodromo);

/*Anade el paciente [paciente] al final de la cola del vacunódromo [vacunodromo]*/
void anadir_paciente(TVACUNODROMO* vacunodromo,TIPOELEMENTOCOLA paciente);

/*Elimina de la cola al primer paciente de la cola del vacunódromo [vacunodromo]*/
void destruir_paciente(TVACUNODROMO* vacunodromo);

/*Imprime la información sobre el primer paciente de la cola del vacunodromo [vacunodromo] y sobre sus vacunas*/
void imprimir_paciente(TVACUNODROMO vacunodromo);

/*Imprime la información del vacunódromo [vacunodromo] y del primer paciente almacenado en la cola de este*/
void imprimir(TVACUNODROMO vacunodromo);

/*Aumenta en 1 el número de dosis administradas de cada una de las vacunas del paciente a la cabeza de la cola de [vacunodromo].
 *si el paciente ha completado el número de dosis totales de cada vacuna, es eliminado del vacunódromo. Si no, vuelve al final de la cola.*/
void vacunar_paciente(TVACUNODROMO* vacunodromo);

/*Elimina toda la información del vacunódromo [vacunodromo] y libera su memoria y la de su contenido*/
void destruir_vacunodromo(TVACUNODROMO* vacunodromo);

/*Lee un fichero y anade los pacientes al vacunodromo. Se asume que viene escrito en el formato especificado por el PDF.
 *Parte de la mejora opcional para leer los datos desde un fichero.*/
void leer_fichero(TVACUNODROMO* vacunodromo,FILE* fpac);

#endif /* VACUNODROMO_H */


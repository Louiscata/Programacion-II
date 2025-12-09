#ifndef VECTORDINAMICO_H
#define VECTORDINAMICO_H

/*Tipo de datos de los elementos del vector*/
typedef float TELEMENTO;
/*tipo opaco, los detalles de implementacion estan ocultos al usuario*/
typedef void * vectorD;
/*Funcion crear: asigna memoria y devuelve la asignacion al vector. Recibe v
 *por referencia para devolver al programa principal la direccion de memoria
 *reservada por este procedimiento*/
void crear(vectorD *v, short longitud);
/*Funcion asignar: Llena una posicion del vector con un valor. Recibe una copia
 *de la direccion de memoria reservada para el vector v*/
void asignar(vectorD *v, short posicion, TELEMENTO valor);

void liberar(vectorD *v);

#endif /* VECTORDINAMICO_H */
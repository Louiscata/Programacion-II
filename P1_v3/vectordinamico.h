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
/*Funcion liberar: libera la memoria reservada para el vector y pone el puntero a NULL*/
void liberar(vectorD *v);
/*Funcion recuperar: devuelve el elemento del vector situado en 'posicion' (empezando en posicion = 0)
 *devuelve 0 en caso de error*/
TELEMENTO recuperar(vectorD v, short posicion);
/*Funcion longitudVector: devuelve la longitud del vector.
 *devuelve 0 en caso de error*/
short longitudVector(vectorD v);

#endif /* VECTORDINAMICO_H */
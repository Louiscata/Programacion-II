/*
 * Autor: Luis Barba Cepedello
 * Fecha: 04/02/2022
 * Ejercicio 4. Solución:
 * a) Las direcciones de memoria &a[0] &a[1] &a[2] y &a[3], al declararlas, son 0xffffcbc0, 0xffffcbc4, 0xffffcbc8 y
 *    0xffffcbcc, respectivamente. Si vamos ejecutando las líneas de una en una, al entrar a la función potencia(),
 *    los watches indican <OUT_OF_SCOPE>. Esto es porque el vector "a" fue declarado en el main(), por lo que no
 *    existe dentro de la función. Al entrar en la función absoluto() sucede lo mismo. Finalmente, al salir de la
 *    función potencia(), las direcciones de memoria vuelven a ser 0xffffcbc0, 0xffffcbc4, 0xffffcbc8 y 0xffffcbcc
 *    (nunca dejaron de serlo, pero vuelven a mostrarse).
 * b) La distancia entre las direcciones de memoria es de 4. Esto es porque cada dirección de memoria tiene capacidad
 *    para almacenar 1 byte, y una variable de tipo "int" ocupa 4 bytes, por lo que se requieren 4 bytes para almacenar
 *    cada elemento del vector.
 */

#include <stdio.h>
#include <stdlib.h>

int absoluto(int n) {
    return (n < 0) ? -n : n;
}

float potencia(int base, int exponente) {
    int valor = 1;
    int i;
    if (base != 0 && exponente != 0){
        for (i = 1; i <= absoluto(exponente); i++)
            valor =  valor * base;
        return (exponente < 0) ? 1.0 / valor : (float)valor;
    }
    else
        printf("'0' elevado a '0' es indeterminado\n");
}

int main(int argc, char** argv) {

    int a[]={2,-2,-3,5},b=4,i;
    float c[4];
    
    for(i=0;i<4;i++){
        c[i]=potencia(a[i],b);
    }
    
    printf("%f, %f, %f, %f, %f",c[0],c[1],c[2],c[3],c[0]*c[1]*(1/c[2])+c[3]);

    return (EXIT_SUCCESS);
}


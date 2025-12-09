#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

/* Este programa pide un parámetro n y busca los primeros n números naturales cuya conversion a hexadecimal
 * se compone unicamente de la cifra f*/

int main(int argc, char** argv){
    
    int n, i;
    long int dec;
    
    printf("\nIntroduzca la cantidad de naturales que desea buscar: ");
    scanf(" %d",&n);
    printf("\n");
    
    char hex[n+1];
    strcpy(hex,"f");
    
    printf("Los %d primeros numeros son:\n",n);
    for(i = 0; i < n; i++){
        dec = (long int)pow((double)16,(double)(i+1)) - 1;
        
        printf("%ld\t%s\n",dec,hex);
        strcat(hex,"f");
        
    }
    
    return(EXIT_SUCCESS);
}
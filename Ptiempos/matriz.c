#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <sys/time.h>

//Las matrices son cuadradas: nfil = ncol
typedef struct{
    long* valores;
    int tam;
}m;
typedef m *MATRIZ;

void crearMatriz(MATRIZ* A,int tam){
    if(*A == NULL){
        struct timeval inicio;
        int i;
        
        gettimeofday(&inicio,NULL);
        srand(inicio.tv_sec + inicio.tv_usec);

        *A = (MATRIZ)malloc(sizeof(m));
        (*A)->valores = (long*)malloc(tam*tam*sizeof(long));
        (*A)->tam = tam;
        for(i = 0;i < tam*tam;i++){
            *(((*A)->valores) + i) = 0;
            *(((*A)->valores) + i) = (long)rand();
        }
    }
    else{
        fprintf(stderr,"\nEsta matriz ya existe");
    }
}

long double sumarMatrices(MATRIZ A,MATRIZ B,MATRIZ* S){
    if(A != NULL && B != NULL && *S != NULL){
        int i;
        clock_t inicio,fin;

        (*S)->tam = A->tam;

        inicio = clock();
        
        for(i = 0;i < (A->tam)*(A->tam);i++)
            *(((*S)->valores) + i) = *((A->valores) + i) + *((B->valores) + i);
        
        fin = clock();
        
        return((fin - inicio) / (double)CLOCKS_PER_SEC);
    }
    else{
        fprintf(stderr,"\nAlguna de las matrices no existe");
        return(0);
    }
}

long double productoMatrices(MATRIZ A,MATRIZ B,MATRIZ* P){
    if(A != NULL && B != NULL && *P != NULL){
        int i,j,k;
        clock_t inicio,fin;

        (*P)->tam = A->tam;

        inicio = clock();
        
        for(i = 0;i < A->tam;i++){
            for(j = 0;j < A->tam;j++){
                for (k = 0;k < A->tam;k++){
                    *((*P)->valores + i * (*P)->tam + j) += (*(A->valores + i * A->tam + k)) * (*(B->valores + k * B->tam + j));
                }
            }
        }
        
        fin = clock();
        return((fin - inicio) / (double)CLOCKS_PER_SEC);
    }
    else{
        fprintf(stderr,"\nAlguna de las matrices no existe");
        return(0);
    }
}

void destruirMatriz(MATRIZ* A){
    if(*A != NULL){
        free((*A)->valores);
        free(*A);
        *A = NULL;
    }
    else{
        fprintf(stderr,"\nLa matriz no existe");
    }
}

void imprimirMatriz(MATRIZ A){
    if(A != NULL){
        int i,j;
        
        for(i = 0;i < (A->tam);i++){
            for(j = 0;j < (A->tam);j++)
                printf("%ld\t",*((A->valores) + i * (A->tam) + j));
            printf("\n");
        }
        printf("\n");
    }
    else{
        fprintf(stderr,"\nLa matriz no existe");
    }
}
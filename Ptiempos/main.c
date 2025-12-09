#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include "matriz.h"

int main(int argc, char** argv){
    if(argc == 5){
        MATRIZ A = NULL,B = NULL,S = NULL,P = NULL;
        int tam,min,max,inc;
        long double tiempo;
        FILE *fsum,*fpro;

        min = atoi(argv[2]);
        max = atoi(argv[3]);
        inc = atoi(argv[4]);

        if((strcmp(argv[1],"-s") == 0 || strcmp(argv[1],"-sp") == 0)){
            if((fsum = fopen("suMat.txt","w")) == NULL){
                fprintf(stderr,"No se pudo abrir el archivo\n");
            }
            else{
                for(tam = min;tam <= max;tam += inc){
                    crearMatriz(&A,tam);
                    crearMatriz(&B,tam);
                    crearMatriz(&S,tam);
                    tiempo = sumarMatrices(A,B,&S);
                    printf("Tiempo de la suma para tamano %d: %Lf\n",tam,tiempo);
                    destruirMatriz(&A);
                    destruirMatriz(&B);
                    destruirMatriz(&S);
                    fprintf(fsum,"%d",tam);
                    fputc('\t',fsum);
                    fprintf(fsum,"%Lf",tiempo);
                    fputc('\n',fsum);
                }
                fclose(fsum);
            }
        }

        if((strcmp(argv[1],"-p") == 0 || strcmp(argv[1],"-sp") == 0)){
            if((fpro = fopen("proMat.txt","w")) == NULL){
                fprintf(stderr,"No se pudo abrir el archivo\n");
            }
            else{
                for(tam = min;tam <= max;tam += inc){
                    crearMatriz(&A,tam);
                    crearMatriz(&B,tam);
                    crearMatriz(&P,tam);
                    tiempo = productoMatrices(A,B,&P);
                    printf("Tiempo del producto para tamano %d: %Lf\n",tam,tiempo);
                    destruirMatriz(&A);
                    destruirMatriz(&B);
                    destruirMatriz(&P);
                    fprintf(fpro,"%d",tam);
                    fputc('\t',fpro);
                    fprintf(fpro,"%Lf",tiempo);
                    fputc('\n',fpro);
                }
                fclose(fpro);
            }
        }
    }
    else
        fprintf(stderr,"Número de argumentos incorrecto. Debe llamar al programa de la siguiente forma:\n"
                "./mat <modo> <tamanho inicial> <tamanho final> <incremento>\n\n"
                "Donde <modo> hace referencia a:\n"
                "<-s> para suma de matrices.\n"
                "<-p> para producto de matrices.\n"
                "<-sp> para suma y producto de matrices.\n");
        
    return (EXIT_SUCCESS);
}


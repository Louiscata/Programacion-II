#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "vectordinamico.h"

#ifndef MAXNAME
#define MAXNAME 28
#endif

int fileToVec(FILE* fp, vectorD* v){
    int i = 0, elemento;
    char c;

    do{
        fscanf(fp,"%d",&elemento);
        asignar(v,(short)i,elemento);
        c = fgetc(fp);
        i++;
    }while(c != EOF);
        
    return(i);
}

int vecToFile(FILE* fp, vectorD v){
    int i = 0, tam;
    
    tam = longitudVector(v);

    fprintf(fp,"%d",recuperar(v,(short)i));
    for(i = 1; i < tam; i++){
        fprintf(fp,",%d",recuperar(v,(short)i));
    }
        
    return(i);
}

int cambioInf(float x, vectorD valor, vectorD* solucion){
    int n,i=0,suma=0,aux;
        
    n = (int)longitudVector(valor);
    
    for (int i=0;i<n;i++){
        asignar(solucion,(short)i,0);
    }
        
    while (suma < x && i < n){
        if (suma + recuperar(valor,(short)i) <= x){
            aux = recuperar(*solucion,(short)i);
            aux++;
            asignar(solucion,(short)i,aux);
            suma += recuperar(valor,(short)i);
        }
        else
            i++;
    }
    
    if (suma==x)
        return 1;
    
    else
    {
        for (i=0 ; i < n ; i++){
            asignar(solucion,(short)i,0);
        }
        return 0;
    }
}

int cambioLim(float x, vectorD valor, vectorD* solucion, vectorD* stock){
    int n, i = 0, suma = 0, ns, np, iaux = 0;
    vectorD aux;
    
    n = (int)longitudVector(valor);
    
    crear(&aux,n);
    for (i=0 ; i < n ; i++){
            iaux = recuperar(*stock,(short)i);
            asignar(&aux,(short)i,iaux);
        }
    
    for (int i=0;i<n;i++){
        asignar(solucion,(short)i,0);
    }
        
    i = 0;
    while (suma < x && i < n){
        if ((suma + recuperar(valor,(short)i) <= x) && (0 < recuperar(aux,(short)i))){
            ns = recuperar(*solucion,(short)i);
            ns++;
            asignar(solucion,(short)i,ns);
            
            np = recuperar(aux,(short)i);
            np--;
            asignar(&aux,(short)i,np);
            
            suma += recuperar(valor,(short)i);
        }
        else
            i++;
    }
    
    if (suma == x){
        for (i=0 ; i < n ; i++){
            iaux = recuperar(aux,(short)i);
            asignar(stock,(short)i,iaux);
        }
        liberar(&aux);
        return 1; 
    }
    else
    {
        for (i=0 ; i < n ; i++){
            asignar(solucion,(short)i,0);
        }
        liberar(&aux);
        return 0;
    }
}

void imprimirSol(vectorD valor, vectorD solucion, float factor){
    int i,tam,aux = 0;
    
    tam = longitudVector(solucion);
    
    for(i = 0; i < tam; i++){
        if(recuperar(solucion,i) != 0){
            aux++;
        }
    }
    
    if(aux != 0){
        printf("---Solucion obtenida---\n");
        for(i = 0; i < tam; i++){
            printf("    %d billete(s)/moneda(s) de %.2f.\n",recuperar(solucion,i),((float)recuperar(valor,i))/factor);     
        }
    }
    else{
        printf("---No se ha podido obtener una solucion---\n");
    }
}

void imprimirStock(vectorD valor, vectorD stock){
    int i,tam;
    
    tam = longitudVector(stock);
    
    printf("\n---Stock---\n");
    for(i = 0 ; i < tam ; i++){
        printf("    Quedan %d billete(s)/moneda(s) de %.2f.\n",recuperar(stock,i),(float)recuperar(valor,i)/100.0);     
    }
}

void aumentarStock(vectorD* stock){
    int tam,i,aux;
    
    tam = longitudVector(*stock);
    
    for(i = 0; i < tam; i++){
        aux = recuperar(*stock,(short)i);
        aux += 10;
        asignar(stock,(short)i,aux);
    }
}

int contarTipos(char* nombre){
    FILE* f;
    int elemento, i = 0;
    char c;
    
    if((f=fopen(nombre,"r")) == NULL){
        fprintf(stderr,"\nError al leer el archivo");
        exit(1);
    }
    
    do{
        fscanf(f,"%d",&elemento);
        c = fgetc(f);
        i++;
    }while(c != EOF);
    
    fclose(f);
    
    return(i);
}

int main(int argc, char** argv){
    int tam;
    float cant,factor;
    char fdivisa[MAXNAME], modo, moneda, operacoin;
    vectorD valor = NULL, solucion = NULL, stock = NULL;
    FILE *fd,*fs;
    
    printf("---Instrucciones de uso---\n"
            "\n"
            "   Para que el programa funcione correctamente, debe haber 4 archivos, con estos nombres:\n"
            "       eur.txt - Contiene los valores de las monedas/billetes de euro.\n"
            "       dol.txt - Contiene los valores de las monedas/billetes de dolar.\n"
            "       csm.txt - Contiene los valores de las monedas/billetes de una divisa personalizada.\n"
            "       stock.txt - Contiene el stock de cada moneda/billete.\n"
            "\n"
            "   Los ficheros de valores deben tener el siguiente formato, con los valores ordenados de mayor a menor:\n"
            "       <valor 1>,<valor 2>,...,<valor n>\n"
            "   Cada dato del fichero stock.txt se asociara con el dato del fichero de valores por orden.\n"
            "   Si el número de datos del fichero de divisa escogido en el programa y el numero de datos del fichero de stock son distintos, el programa no funcionara.\n"
            "\n"
            "   Por ultimo, si escoge la opcion de divisa personalizada se le pedira que introduzca un factor.\n"
            "   Esto es por si su moneda cuenta con unidades divisibles (ej: euros divisibles en centimos).\n"
            "   Para los euros el factor seria 100, pues 1 euro equivale a 100 centimos.\n"
            "   Se asume que los datos de csm.txt vienen en la unidad indivisible (ej: centimos).\n"
            "   Se asume que el usuario introducira las cantidades en la unidad divisible (ej: euros).\n\n");
    
    printf("---Modo de ejecucion---\n    [1] Monedas y billetes infinitos.\n    [2] Monedas y billetes limitados.\n");
    do{
        printf("Opcion: ");
        scanf(" %c",&modo);
        printf("\n");
        if(modo != '1' && modo != '2')
            printf("Opcion no valida. Vuelva a introducir el modo de ejecucion.\n");
    }while(modo != '1' && modo != '2');
    
    printf("---Tipo de divisa---\n    [1] Euro.\n    [2] Dolar.\n    [3] Personalizado.\n");
    do{
        printf("Opcion: ");
        scanf(" %c",&moneda);
        if(moneda != '1' && moneda != '2' && moneda != '3')
            printf("Opcion no valida. Vuelva a introducir la divisa.\n");
    }while(moneda != '1' && moneda != '2' && moneda != '3');
    
    switch(modo){
        case '1':
            switch(moneda){
                case '1':
                    tam = 15;                    
                    strncpy(fdivisa,"eur.txt",MAXNAME);
                    
                    factor = 100;
                    
                    break;
                    
                case '2':
                    tam = 12;
                    strncpy(fdivisa,"dol.txt",MAXNAME);
                    
                    factor = 100;
                    
                    break;
                    
                case '3':
                    tam = contarTipos("csm.txt");
                    strncpy(fdivisa,"csm.txt",MAXNAME);
                    
                    printf("\nFactor: ");
                    scanf(" %f",&factor);
                    
                    break;
            }
            
            if((fd=fopen(fdivisa,"r")) == NULL){
                fprintf(stderr,"\nError al leer el archivo");
                exit(1);
            }
            
            crear(&valor,tam);
            crear(&solucion,tam);
            fileToVec(fd,&valor);
            
            fclose(fd);
            
            do{
                printf("\n---------------------------------------------\n");
                printf("Escoja una operacion a realizar\n    [1] Pedir cambio.\n    [0] Salir del programa.\n");
                printf("Opcion: ");
                scanf(" %c",&operacoin); 
                printf("\n");
                switch(operacoin){
                    case '1':
                        printf("Introduzca la cantidad de dinero: ");
                        scanf(" %f",&cant);
                        printf("\n");
                        cant = (int)(cant * factor);

                        cambioInf(cant,valor,&solucion);
                        
                        imprimirSol(valor,solucion,factor);

                        break;
                    case '0':
                        liberar(&solucion);
                        liberar(&valor);
                        
                        break;
                    default:
                        printf("Opcion no valida. Vuelva a introducirla.\n");
                    }
            }while(operacoin != '0');
                                
            break;
            
        case '2':            
            switch(moneda){
                case '1':
                    tam = 15;
                    strncpy(fdivisa,"eur.txt",MAXNAME);
                    
                    factor = 100;
                    
                    break;
                    
                case '2':
                    tam = 12;
                    strncpy(fdivisa,"dol.txt",MAXNAME);
                    
                    factor = 100;
                                        
                    break;
                    
                case '3':
                    tam = contarTipos("csm.txt");
                    strncpy(fdivisa,"csm.txt",MAXNAME);
                    
                    printf("\nFactor: ");
                    scanf(" %f",&factor);
                                        
                    break;
            }
            
            if(contarTipos(fdivisa) != contarTipos("stock.txt")){
                fprintf(stderr,"El número de valores en los ficheros de divisa y de stock no coincide.");
                exit(1);
            }
                    
            if((fd=fopen(fdivisa,"r")) == NULL){
                fprintf(stderr,"\nError al leer el archivo");
                exit(1);
            }
            
            if((fs=fopen("stock.txt","r")) == NULL){
                        fprintf(stderr,"\nError al leer el archivo");
                        exit(1);
                    }
            
            crear(&valor,tam);
            crear(&solucion,tam);
            crear(&stock,tam);
            fileToVec(fd,&valor);
            fileToVec(fs,&stock);
                    
            fclose(fs);
            fclose(fd);

            imprimirStock(valor,stock);
                    
            do{
                printf("\n---------------------------------------------\n");
                printf("Escoja una operacion a realizar:\n    [1] Pedir cambio.\n    [2] Aumentar el stock\n    [0] Salir del programa.\n");
                printf("Opcion: ");
                scanf(" %c",&operacoin);
                printf("\n");
                switch(operacoin){
                    case '1':
                        printf("Introduzca la cantidad de dinero: ");
                        scanf(" %f",&cant);
                        printf("\n");
                        cant =(int)(cant * 100);

                        cambioLim(cant,valor,&solucion,&stock);
                        
                        imprimirSol(valor,solucion,factor);
                        imprimirStock(valor,stock);
                                
                        break;
                        
                    case '2':
                        aumentarStock(&stock);
                        imprimirStock(valor,stock);
                        
                        break;
                        
                    case '0':
                        if((fs=fopen("stock.txt","w")) == NULL){
                            fprintf(stderr,"\nError al abrir el archivo");
                            exit(1);
                        }
                                
                        vecToFile(fs,stock);
                                
                        fclose(fs);
                                
                        liberar(&stock);
                        liberar(&solucion);
                        liberar(&valor);
                                
                        break;
                        
                    default:
                        printf("Opcion no valida. Vuelva a introducirla.\n");
                }
            }while(operacoin != '0');
            
            break;
    }
    
    return (EXIT_SUCCESS);
}
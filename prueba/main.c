/*
 * Click nbfs://nbhost/SystemFileSystem/Templates/Licenses/license-default.txt to change this license
 * Click nbfs://nbhost/SystemFileSystem/Templates/cFiles/main.c to edit this template
 */

/* 
 * File:   main.c
 * Author: lbcpd
 *
 * Created on 2 de febrero de 2022, 18:07
 */

#include <stdio.h>
#include <stdlib.h>

/*
 *
 */

int main(int argc, char** argv) {  
    
    int a=-1,b=-1,c=-1;
    printf("Buenas tardes. Digame dos numeros:\n");
    scanf("%d %d",&a,&b);
    c=a+b;
    printf("\n%d+%d=%d\n",a,b,c);
    
    return (EXIT_SUCCESS);
}


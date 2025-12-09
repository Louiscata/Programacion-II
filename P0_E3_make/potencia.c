/* La función absoluto() debe ir antes que potencia(), pues la segunda emplea la primera. No es un fallo que impida
   el funcionamiento del programa, pero NetBeans da una advertencia. Es recomendable ponerla antes. */
int absoluto(int n) {
    return (n < 0) ? -n : n; //return (n < 0) ? n : n; Hay que poner la n del "if" en negativo
}

float potencia(int base, int exponente) { //int potencia(int base, int exponente) El valor devuelto debe ser un float
    int valor = 1;
    int i;
    for (i = 1; i <= absoluto(exponente); i++)
        valor =  valor * base;
    return (exponente < 0) ? 1.0 / valor : (float)valor;
    //return (exponente < 0) ? 1 / valor : valor; El resultado de 1 / valor ya debe ser un float, ya que si no devolverá un valor incorrecto
}
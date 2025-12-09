int factorial(int n) {
    int valor = 1;
    if (n >= 0) {
        int i;
        for (i = 1; i <= n; i++) //for (i = 0; i <= n; i++) i debe comenzar en 1
            valor = valor * i;
    }
    return valor;
}


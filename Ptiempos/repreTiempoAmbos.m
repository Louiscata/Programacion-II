clear all
clf
close all

%CARGA DE DATOS
t=load('suMat.txt'); %Carga en memoria el fichero


x=t(:,1); %Eje x: n, primera columna
y_bs=t(:,2); %Eje y: tiempos t(n), segunda columna

pol=polyfit(x,y_bs,2); % ajustamos los puntos por minimos cuadrados a un polinomio de grado 2

yajustadas = polyval(pol,x);

%REPRESENTACIÓN GRÁFICA

plot(x, y_bs, '*b', x, yajustadas, '-r' ); 

%legend('empirica','ajuste');


title('Suma Matrices ');
xlabel ('Tamanho de la matriz n*n');
ylabel ('Tiempo (segs)');

hold on

%CARGA DE DATOS
t=load('proMat.txt'); %Carga en memoria el fichero


x=t(:,1); %Eje x: n, primera columna
y_bs=t(:,2); %Eje y: tiempos t(n), segunda columna

pol=polyfit(x,y_bs,3); % ajustamos los puntos por minimos cuadrados a un polinomio de grado 3

yajustadas = polyval(pol,x);

%REPRESENTACIÓN GRÁFICA

plot(x, y_bs, '*c', x, yajustadas, '-k' ); 

legend('empirica (sum)','ajuste (sum)','empirica (pro)','ajuste (pro)');


title('Multiplicacion matrices ');
xlabel ('Tamanho de la matriz n*n');
ylabel ('Tiempo (segs)');


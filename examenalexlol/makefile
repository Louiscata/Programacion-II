#opciones de compilacion, muestra todos los warnings (-Wall)
CC=gcc -Wall

#nombre del ejecutable o archivo de salida
OUTPUT = mamaguebo

#archivos .c
SRCS = mamaguebo.c

#ficheros .o: todos los .o con un analogo .c
OBJS = $(SRCS:.c=.o)

#REGLA 1: genera el ejecutable
$(OUTPUT): $(OBJS)
	$(CC) -o $(OUTPUT) $(OBJS)
	
#REGLA 2: genera los .o cuando es necesario
%.o: %.c
	$(CC) -c -o $@ $<
	
# REGLA 3: borra el ejecutable
cleanall: clean
	rm   -f $(OUTPUT) 

# REGLA 4: borra los ficheros .o y los de backup
clean:
	rm -f *.o *~
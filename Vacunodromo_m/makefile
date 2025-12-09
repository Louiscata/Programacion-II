#warnings
CC=gcc -Wall

#carpeta de las cabeceras
HEADER_FILES_DIR = ./TAD

#opciones de compilacion, indica donde estan los archivos .h
INCLUDES = -I $(HEADER_FILES_DIR)

#nombre del ejecutable o archivo de salida
OUTPUT = vacunodromo

#ficheros .h.  Si hay varios, se precede cada uno con $(HEADER_FILES_DIR)/
LIB_HEADERS = $(HEADER_FILES_DIR)/lista.h $(HEADER_FILES_DIR)/cola.h ./vacunodromo.h

#FUENTES: todos los archivos .c necesarios
SRCS = ./main.c ./vacunodromo.c $(HEADER_FILES_DIR)/lista.c $(HEADER_FILES_DIR)/cola.c

#ficheros .o: todos los .o con un analogo .c en SRCS
OBJS = $(SRCS:.c=.o)

#REGLA 1: genera el ejecutable, dependencia de los .o 
$(OUTPUT): $(OBJS)
	$(CC) -o $(OUTPUT) $(OBJS) $(LIBS)
	
#REGLA 2: genera los .o cuando es necesario, dependencia de los .c y .h
%.o: %.c $(LIB_HEADERS)
	$(CC) -c -o $@ $< $(INCLUDES)
	
# REGLA 3: borra el ejecutable (prerrequisito: clean)
cleanall: clean
	rm   -f $(OUTPUT) 

# REGLA 4: borra los ficheros .o y los de backup (terminan en ~)
clean:
	rm -f *.o *~ $(HEADER_FILES_DIR)/*.o $(HEADER_FILES_DIR)/*.~
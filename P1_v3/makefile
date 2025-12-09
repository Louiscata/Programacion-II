#compilacion y warnings
CC=gcc -Wall

#carpeta de las cabeceras
HEADER_FILES_DIR = .

#carpeta de los .h
INCLUDES = -I $(HEADER_FILES_DIR)

#nombre del ejecutable
OUTPUT = ejecutable

#ficheros .h
HEADERS = $(HEADER_FILES_DIR)/vectordinamico.h

#ficheros .c
SRCS = main.c vectordinamico.c

#ficheros .o (analogos a los .c)
OBJS = $(SRCS:.c=.o)

#REGLA 1: genera el ejecutable
$(OUTPUT): $(OBJS)
	$(CC) -o $(OUTPUT) $(OBJS)
	
#REGLA 2: genera los .o cuando es necesario
%.o: %.c $(HEADERS)
	$(CC) -c -o $@ $< $(INCLUDES)
	
# REGLA 3: borra el ejecutable
cleanall: clean
	rm   -f $(OUTPUT) 

# REGLA 4: borra los ficheros .o y los de backup
clean:
	rm -f *.o *~
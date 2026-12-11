CC   = gcc
ARCH = -m64

SEC  = -fno-stack-protector -no-pie

CFLAGS  = -Wall -Wextra -std=c11 -O0 -g $(ARCH) $(SEC)
LDFLAGS = $(ARCH)

BIN  = inventario
OBJS = main.o tui.o usuarios.o datos.o procesamiento.o ficheros.o win.o

all: $(BIN)

$(BIN): $(OBJS)
	$(CC) $(CFLAGS) -o $(BIN) $(OBJS) $(LDFLAGS)

main.o: main.c tui.h comun.h
	$(CC) $(CFLAGS) -c main.c

tui.o: tui.c tui.h comun.h usuarios.h datos.h procesamiento.h ficheros.h
	$(CC) $(CFLAGS) -c tui.c

usuarios.o: usuarios.c usuarios.h comun.h ficheros.h
	$(CC) $(CFLAGS) -c usuarios.c

datos.o: datos.c datos.h comun.h
	$(CC) $(CFLAGS) -c datos.c

procesamiento.o: procesamiento.c procesamiento.h comun.h
	$(CC) $(CFLAGS) -c procesamiento.c

ficheros.o: ficheros.c ficheros.h comun.h
	$(CC) $(CFLAGS) -c ficheros.c

win.o: win.c win.h
	$(CC) $(CFLAGS) -c win.c

clean:
	rm -f $(OBJS) $(BIN)

rebuild: clean all

.PHONY: all clean rebuild


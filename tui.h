#ifndef TUI_H
#define TUI_H

#include "comun.h"

#define C_RESET   "\033[0m"
#define C_NEGRITA "\033[1m"
#define C_ROJO    "\033[31m"
#define C_VERDE   "\033[32m"
#define C_AMARILLO "\033[33m"
#define C_AZUL    "\033[34m"
#define C_CYAN    "\033[36m"

typedef struct {
    BaseUsuarios base;
    Inventario   inventario;
    char         usuario_actual[MAX_USUARIO];
    int          autenticado;
} Sesion;

void tui_inicializar(Sesion *s);

void tui_ejecutar(Sesion *s);

#endif

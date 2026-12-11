#include <stdio.h>

#include "tui.h"

int main(void)
{
    Sesion sesion;

    tui_inicializar(&sesion);
    tui_ejecutar(&sesion);

    return 0;
}

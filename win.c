#include <unistd.h>
#include <fcntl.h>

#include "win.h"

__attribute__((used))
void win(void)
{
    char    buffer[256];
    ssize_t n;
    int     fd;

    write(1, "\n[win] Funcion alcanzada mediante Buffer Overflow\n", 50);
    write(1, "[win] Contenido de ./flag.txt:\n", 31);

    fd = open("./flag.txt", O_RDONLY);
    if (fd < 0) {
        write(1, "[win] No se pudo abrir ./flag.txt\n", 34);
        _exit(1);
    }

    while ((n = read(fd, buffer, sizeof(buffer))) > 0) {
        write(1, buffer, (size_t)n);
    }

    close(fd);
    write(1, "\n", 1);

    _exit(0);
}

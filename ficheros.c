#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ficheros.h"

static void quitar_salto(char *linea)
{
    size_t len = strlen(linea);
    while (len > 0 && (linea[len - 1] == '\n' || linea[len - 1] == '\r')) {
        linea[len - 1] = '\0';
        len--;
    }
}

int fichero_cargar_usuarios(BaseUsuarios *base)
{
    FILE *f;
    char  linea[MAX_LINEA];

    base->total = 0;

    f = fopen(RUTA_USUARIOS, "r");
    if (f == NULL) {

        return OK;
    }

    while (fgets(linea, sizeof(linea), f) != NULL &&
           base->total < MAX_USUARIOS) {
        char *usuario;
        char *hash;

        quitar_salto(linea);
        if (linea[0] == '\0') {
            continue;
        }

        usuario = strtok(linea, "|");
        hash    = strtok(NULL, "|");
        if (usuario == NULL || hash == NULL) {
            continue;
        }

        strncpy(base->usuarios[base->total].usuario, usuario, MAX_USUARIO - 1);
        base->usuarios[base->total].usuario[MAX_USUARIO - 1] = '\0';

        strncpy(base->usuarios[base->total].hash_password, hash, MAX_HASH - 1);
        base->usuarios[base->total].hash_password[MAX_HASH - 1] = '\0';

        base->total++;
    }

    fclose(f);
    return OK;
}

int fichero_guardar_usuarios(const BaseUsuarios *base)
{
    FILE *f;
    int   i;

    f = fopen(RUTA_USUARIOS, "w");
    if (f == NULL) {
        return ERR_FICHERO;
    }

    for (i = 0; i < base->total; i++) {
        if (fprintf(f, "%s|%s\n",
                    base->usuarios[i].usuario,
                    base->usuarios[i].hash_password) < 0) {
            fclose(f);
            return ERR_FICHERO;
        }
    }

    fclose(f);
    return OK;
}

void fichero_ruta_inventario(const char *usuario, char *destino, size_t tam)
{

    snprintf(destino, tam, "%s%s%s", PREFIJO_INV, usuario, SUFIJO_INV);
}

int fichero_cargar_inventario(const char *usuario, Inventario *inv)
{
    FILE *f;
    char  ruta[MAX_LINEA];
    char  linea[MAX_LINEA];

    inv->total        = 0;
    inv->siguiente_id = 1;

    fichero_ruta_inventario(usuario, ruta, sizeof(ruta));

    f = fopen(ruta, "r");
    if (f == NULL) {

        return OK;
    }

    while (fgets(linea, sizeof(linea), f) != NULL &&
           inv->total < MAX_PRODUCTOS) {
        Producto *p;
        char *tok;

        quitar_salto(linea);
        if (linea[0] == '\0') {
            continue;
        }

        p = &inv->productos[inv->total];

        tok = strtok(linea, "|");
        if (tok == NULL) continue;
        p->id = atoi(tok);

        tok = strtok(NULL, "|");
        if (tok == NULL) continue;
        strncpy(p->nombre, tok, MAX_NOMBRE - 1);
        p->nombre[MAX_NOMBRE - 1] = '\0';

        tok = strtok(NULL, "|");
        if (tok == NULL) continue;
        strncpy(p->categoria, tok, MAX_CATEGORIA - 1);
        p->categoria[MAX_CATEGORIA - 1] = '\0';

        tok = strtok(NULL, "|");
        if (tok == NULL) continue;
        p->cantidad = atoi(tok);

        tok = strtok(NULL, "|");
        if (tok == NULL) continue;
        p->precio = atof(tok);

        tok = strtok(NULL, "|");
        if (tok == NULL) continue;
        strncpy(p->proveedor, tok, MAX_PROVEEDOR - 1);
        p->proveedor[MAX_PROVEEDOR - 1] = '\0';

        if (p->id >= inv->siguiente_id) {
            inv->siguiente_id = p->id + 1;
        }

        inv->total++;
    }

    fclose(f);
    return OK;
}

int fichero_guardar_inventario(const char *usuario, const Inventario *inv)
{
    FILE *f;
    char  ruta[MAX_LINEA];
    int   i;

    fichero_ruta_inventario(usuario, ruta, sizeof(ruta));

    f = fopen(ruta, "w");
    if (f == NULL) {
        return ERR_FICHERO;
    }

    for (i = 0; i < inv->total; i++) {
        const Producto *p = &inv->productos[i];
        if (fprintf(f, "%d|%s|%s|%d|%.2f|%s\n",
                    p->id, p->nombre, p->categoria,
                    p->cantidad, p->precio, p->proveedor) < 0) {
            fclose(f);
            return ERR_FICHERO;
        }
    }

    fclose(f);
    return OK;
}

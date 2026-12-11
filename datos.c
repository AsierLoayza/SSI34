#include <stdio.h>
#include <string.h>
#include <ctype.h>

#include "datos.h"

static int contiene_sin_case(const char *pajar, const char *aguja)
{
    size_t lp = strlen(pajar);
    size_t la = strlen(aguja);
    size_t i, j;

    if (la == 0) {
        return 1;
    }
    if (la > lp) {
        return 0;
    }

    for (i = 0; i + la <= lp; i++) {
        for (j = 0; j < la; j++) {
            if (tolower((unsigned char)pajar[i + j]) !=
                tolower((unsigned char)aguja[j])) {
                break;
            }
        }
        if (j == la) {
            return 1;
        }
    }
    return 0;
}

void datos_init(Inventario *inv)
{
    inv->total        = 0;
    inv->siguiente_id = 1;
}

int datos_validar(const char *nombre, const char *categoria,
                  int cantidad, double precio, const char *proveedor)
{
    if (nombre == NULL || categoria == NULL || proveedor == NULL) {
        return ERR_VALIDACION;
    }

    if (strlen(nombre) == 0 || strlen(nombre) >= MAX_NOMBRE) {
        return ERR_VALIDACION;
    }
    if (strlen(categoria) >= MAX_CATEGORIA) {
        return ERR_VALIDACION;
    }
    if (strlen(proveedor) >= MAX_PROVEEDOR) {
        return ERR_VALIDACION;
    }

    if (cantidad < 0 || precio < 0.0) {
        return ERR_VALIDACION;
    }

    if (strchr(nombre, '|') || strchr(categoria, '|') ||
        strchr(proveedor, '|')) {
        return ERR_VALIDACION;
    }
    return OK;
}

int datos_crear(Inventario *inv,
                const char *nombre, const char *categoria,
                int cantidad, double precio, const char *proveedor)
{
    Producto *p;

    if (inv->total >= MAX_PRODUCTOS) {
        return ERR_LLENO;
    }
    if (datos_validar(nombre, categoria, cantidad, precio, proveedor) != OK) {
        return ERR_VALIDACION;
    }

    p = &inv->productos[inv->total];
    p->id = inv->siguiente_id;

    strncpy(p->nombre, nombre, MAX_NOMBRE - 1);
    p->nombre[MAX_NOMBRE - 1] = '\0';
    strncpy(p->categoria, categoria, MAX_CATEGORIA - 1);
    p->categoria[MAX_CATEGORIA - 1] = '\0';
    strncpy(p->proveedor, proveedor, MAX_PROVEEDOR - 1);
    p->proveedor[MAX_PROVEEDOR - 1] = '\0';

    p->cantidad = cantidad;
    p->precio   = precio;

    inv->total++;
    inv->siguiente_id++;

    return p->id;
}

int datos_buscar_por_id(const Inventario *inv, int id)
{
    int i;
    for (i = 0; i < inv->total; i++) {
        if (inv->productos[i].id == id) {
            return i;
        }
    }
    return ERR_NO_ENCONTRADO;
}

int datos_modificar(Inventario *inv, int id,
                    const char *nombre, const char *categoria,
                    int cantidad, double precio, const char *proveedor)
{
    int idx;
    Producto *p;

    idx = datos_buscar_por_id(inv, id);
    if (idx == ERR_NO_ENCONTRADO) {
        return ERR_NO_ENCONTRADO;
    }
    if (datos_validar(nombre, categoria, cantidad, precio, proveedor) != OK) {
        return ERR_VALIDACION;
    }

    p = &inv->productos[idx];
    strncpy(p->nombre, nombre, MAX_NOMBRE - 1);
    p->nombre[MAX_NOMBRE - 1] = '\0';
    strncpy(p->categoria, categoria, MAX_CATEGORIA - 1);
    p->categoria[MAX_CATEGORIA - 1] = '\0';
    strncpy(p->proveedor, proveedor, MAX_PROVEEDOR - 1);
    p->proveedor[MAX_PROVEEDOR - 1] = '\0';
    p->cantidad = cantidad;
    p->precio   = precio;

    return OK;
}

int datos_eliminar(Inventario *inv, int id)
{
    int idx;
    int i;

    idx = datos_buscar_por_id(inv, id);
    if (idx == ERR_NO_ENCONTRADO) {
        return ERR_NO_ENCONTRADO;
    }

    for (i = idx; i < inv->total - 1; i++) {
        inv->productos[i] = inv->productos[i + 1];
    }
    inv->total--;

    return OK;
}

int datos_buscar(const Inventario *inv, CriterioBusqueda criterio,
                 const char *texto, int *resultados, int max)
{
    int i;
    int encontrados = 0;

    for (i = 0; i < inv->total && encontrados < max; i++) {
        const Producto *p = &inv->productos[i];
        const char *campo;

        switch (criterio) {
            case BUSCAR_NOMBRE:    campo = p->nombre;    break;
            case BUSCAR_CATEGORIA: campo = p->categoria; break;
            case BUSCAR_PROVEEDOR: campo = p->proveedor; break;
            default:               return ERR_VALIDACION;
        }

        if (contiene_sin_case(campo, texto)) {
            resultados[encontrados++] = i;
        }
    }

    return encontrados;
}

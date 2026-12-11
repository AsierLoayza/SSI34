#ifndef DATOS_H
#define DATOS_H

#include "comun.h"

typedef enum {
    BUSCAR_NOMBRE = 1,
    BUSCAR_CATEGORIA,
    BUSCAR_PROVEEDOR
} CriterioBusqueda;

void datos_init(Inventario *inv);

int datos_validar(const char *nombre, const char *categoria,
                  int cantidad, double precio, const char *proveedor);

int datos_crear(Inventario *inv,
                const char *nombre, const char *categoria,
                int cantidad, double precio, const char *proveedor);

int datos_buscar_por_id(const Inventario *inv, int id);

int datos_modificar(Inventario *inv, int id,
                    const char *nombre, const char *categoria,
                    int cantidad, double precio, const char *proveedor);

int datos_eliminar(Inventario *inv, int id);

int datos_buscar(const Inventario *inv, CriterioBusqueda criterio,
                 const char *texto, int *resultados, int max);

#endif

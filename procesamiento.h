#ifndef PROCESAMIENTO_H
#define PROCESAMIENTO_H

#include "comun.h"

typedef enum {
    ORDEN_NOMBRE = 1,
    ORDEN_PRECIO,
    ORDEN_CANTIDAD
} CampoOrden;

typedef struct {
    int    num_productos;
    long   unidades_totales;
    double valor_total;
    double precio_medio;
    int    idx_mas_caro;
    int    idx_mas_barato;
} Resumen;

void proc_ordenar(const Inventario *inv, CampoOrden campo,
                  int ascendente, int *orden);

int proc_filtrar_categoria(const Inventario *inv, const char *categoria,
                           int *resultados, int max);

int proc_filtrar_stock_bajo(const Inventario *inv, int umbral,
                            int *resultados, int max);

void proc_estadisticas(const Inventario *inv, Resumen *res);

#endif

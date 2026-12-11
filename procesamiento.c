#include <string.h>
#include <strings.h>

#include "procesamiento.h"

static int comparar(const Inventario *inv, int ia, int ib,
                    CampoOrden campo, int ascendente)
{
    const Producto *a = &inv->productos[ia];
    const Producto *b = &inv->productos[ib];
    int cmp = 0;

    switch (campo) {
        case ORDEN_NOMBRE:
            cmp = strcasecmp(a->nombre, b->nombre);
            break;
        case ORDEN_PRECIO:
            if (a->precio < b->precio)      cmp = -1;
            else if (a->precio > b->precio) cmp = 1;
            else                            cmp = 0;
            break;
        case ORDEN_CANTIDAD:
            cmp = a->cantidad - b->cantidad;
            break;
        default:
            cmp = 0;
            break;
    }

    return ascendente ? cmp : -cmp;
}

void proc_ordenar(const Inventario *inv, CampoOrden campo,
                  int ascendente, int *orden)
{
    int n = inv->total;
    int i, j;

    for (i = 0; i < n; i++) {
        orden[i] = i;
    }

    for (i = 1; i < n; i++) {
        int clave = orden[i];
        j = i - 1;
        while (j >= 0 &&
               comparar(inv, orden[j], clave, campo, ascendente) > 0) {
            orden[j + 1] = orden[j];
            j--;
        }
        orden[j + 1] = clave;
    }
}

int proc_filtrar_categoria(const Inventario *inv, const char *categoria,
                           int *resultados, int max)
{
    int i;
    int n = 0;

    for (i = 0; i < inv->total && n < max; i++) {
        if (strcasecmp(inv->productos[i].categoria, categoria) == 0) {
            resultados[n++] = i;
        }
    }
    return n;
}

int proc_filtrar_stock_bajo(const Inventario *inv, int umbral,
                            int *resultados, int max)
{
    int i;
    int n = 0;

    for (i = 0; i < inv->total && n < max; i++) {
        if (inv->productos[i].cantidad <= umbral) {
            resultados[n++] = i;
        }
    }
    return n;
}

void proc_estadisticas(const Inventario *inv, Resumen *res)
{
    int i;
    double suma_precios = 0.0;

    res->num_productos    = inv->total;
    res->unidades_totales = 0;
    res->valor_total      = 0.0;
    res->precio_medio     = 0.0;
    res->idx_mas_caro     = -1;
    res->idx_mas_barato   = -1;

    if (inv->total == 0) {
        return;
    }

    res->idx_mas_caro   = 0;
    res->idx_mas_barato = 0;

    for (i = 0; i < inv->total; i++) {
        const Producto *p = &inv->productos[i];

        res->unidades_totales += p->cantidad;
        res->valor_total      += p->precio * (double)p->cantidad;
        suma_precios          += p->precio;

        if (p->precio > inv->productos[res->idx_mas_caro].precio) {
            res->idx_mas_caro = i;
        }
        if (p->precio < inv->productos[res->idx_mas_barato].precio) {
            res->idx_mas_barato = i;
        }
    }

    res->precio_medio = suma_precios / (double)inv->total;
}

#ifndef FICHEROS_H
#define FICHEROS_H

#include "comun.h"

int fichero_cargar_usuarios(BaseUsuarios *base);

int fichero_guardar_usuarios(const BaseUsuarios *base);

void fichero_ruta_inventario(const char *usuario, char *destino, size_t tam);

int fichero_cargar_inventario(const char *usuario, Inventario *inv);

int fichero_guardar_inventario(const char *usuario, const Inventario *inv);

#endif

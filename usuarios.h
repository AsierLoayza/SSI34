#ifndef USUARIOS_H
#define USUARIOS_H

#include "comun.h"

void usuarios_hash(const char *texto, char *destino, size_t tam);

int usuarios_buscar(const BaseUsuarios *base, const char *nombre);

int usuarios_validar_nombre(const char *nombre);

int usuarios_registrar(BaseUsuarios *base,
                       const char *nombre, const char *password);

int usuarios_login(const BaseUsuarios *base,
                   const char *nombre, const char *password);

#endif

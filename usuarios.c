#include <stdio.h>
#include <string.h>

#include "usuarios.h"
#include "ficheros.h"

void usuarios_hash(const char *texto, char *destino, size_t tam)
{
    unsigned long hash = 5381UL;
    int c;

    while ((c = (unsigned char)*texto++) != 0) {
        hash = ((hash << 5) + hash) + (unsigned long)c;
    }

    snprintf(destino, tam, "%08lx", hash);
}

int usuarios_buscar(const BaseUsuarios *base, const char *nombre)
{
    int i;
    for (i = 0; i < base->total; i++) {
        if (strcmp(base->usuarios[i].usuario, nombre) == 0) {
            return i;
        }
    }
    return ERR_NO_ENCONTRADO;
}

int usuarios_validar_nombre(const char *nombre)
{
    size_t len;
    size_t i;

    if (nombre == NULL) {
        return ERR_VALIDACION;
    }

    len = strlen(nombre);
    if (len == 0 || len >= MAX_USUARIO) {
        return ERR_VALIDACION;
    }

    for (i = 0; i < len; i++) {
        char ch = nombre[i];
        if (ch == ' ' || ch == '\t' || ch == '|') {
            return ERR_VALIDACION;
        }
    }

    return OK;
}

int usuarios_registrar(BaseUsuarios *base,
                       const char *nombre, const char *password)
{
    Usuario *nuevo;

    if (usuarios_validar_nombre(nombre) != OK) {
        return ERR_VALIDACION;
    }

    if (password == NULL || strlen(password) < 4) {
        return ERR_VALIDACION;
    }

    if (usuarios_buscar(base, nombre) != ERR_NO_ENCONTRADO) {
        return ERR_DUPLICADO;
    }

    if (base->total >= MAX_USUARIOS) {
        return ERR_LLENO;
    }

    nuevo = &base->usuarios[base->total];
    strncpy(nuevo->usuario, nombre, MAX_USUARIO - 1);
    nuevo->usuario[MAX_USUARIO - 1] = '\0';
    usuarios_hash(password, nuevo->hash_password, MAX_HASH);
    base->total++;

    if (fichero_guardar_usuarios(base) != OK) {
        return ERR_FICHERO;
    }

    return OK;
}

int usuarios_login(const BaseUsuarios *base,
                   const char *nombre, const char *password)
{
    int  idx;
    char hash[MAX_HASH];

    idx = usuarios_buscar(base, nombre);
    if (idx == ERR_NO_ENCONTRADO) {
        return ERR_CREDENCIALES;
    }

    usuarios_hash(password, hash, MAX_HASH);

    if (strcmp(base->usuarios[idx].hash_password, hash) != 0) {
        return ERR_CREDENCIALES;
    }

    return OK;
}

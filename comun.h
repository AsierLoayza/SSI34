#ifndef COMUN_H
#define COMUN_H

#define MAX_NOMBRE      64
#define MAX_CATEGORIA   32
#define MAX_PROVEEDOR   48
#define MAX_USUARIO     32
#define MAX_PASSWORD    64
#define MAX_HASH        32
#define MAX_LINEA      512

#define MAX_PRODUCTOS 1000
#define MAX_USUARIOS   100

#define RUTA_USUARIOS "usuarios.dat"
#define PREFIJO_INV   "inventario_"
#define SUFIJO_INV    ".dat"

#define OK                0
#define ERR_GENERICO     -1
#define ERR_FICHERO      -2
#define ERR_LLENO        -3
#define ERR_DUPLICADO    -4
#define ERR_NO_ENCONTRADO -5
#define ERR_VALIDACION   -6
#define ERR_CREDENCIALES -7

typedef struct {
    int    id;
    char   nombre[MAX_NOMBRE];
    char   categoria[MAX_CATEGORIA];
    int    cantidad;
    double precio;
    char   proveedor[MAX_PROVEEDOR];
} Producto;

typedef struct {
    Producto productos[MAX_PRODUCTOS];
    int      total;
    int      siguiente_id;
} Inventario;

typedef struct {
    char usuario[MAX_USUARIO];
    char hash_password[MAX_HASH];
} Usuario;

typedef struct {
    Usuario usuarios[MAX_USUARIOS];
    int     total;
} BaseUsuarios;

#endif

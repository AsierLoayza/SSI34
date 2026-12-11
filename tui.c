#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "tui.h"
#include "usuarios.h"
#include "datos.h"
#include "procesamiento.h"
#include "ficheros.h"

static void leer_linea(char *buffer, size_t tam)
{
    if (fgets(buffer, (int)tam, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }

    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n') {
        buffer[len - 1] = '\0';
    } else {

        int c;
        while ((c = getchar()) != '\n' && c != EOF) {

        }
    }
}

static void leer_cadena(const char *prompt, char *buffer, size_t tam)
{
    printf("%s", prompt);
    fflush(stdout);
    leer_linea(buffer, tam);
}

static int leer_entero(const char *prompt, int *valor)
{
    char   linea[MAX_LINEA];
    char  *fin;
    long   n;

    printf("%s", prompt);
    fflush(stdout);
    leer_linea(linea, sizeof(linea));

    if (linea[0] == '\0') {
        return ERR_VALIDACION;
    }

    n = strtol(linea, &fin, 10);
    if (*fin != '\0') {
        return ERR_VALIDACION;
    }

    *valor = (int)n;
    return OK;
}

static int leer_decimal(const char *prompt, double *valor)
{
    char   linea[MAX_LINEA];
    char  *fin;
    double n;

    printf("%s", prompt);
    fflush(stdout);
    leer_linea(linea, sizeof(linea));

    if (linea[0] == '\0') {
        return ERR_VALIDACION;
    }

    n = strtod(linea, &fin);
    if (*fin != '\0') {
        return ERR_VALIDACION;
    }

    *valor = n;
    return OK;
}

static void pausar(void)
{
    char linea[MAX_LINEA];
    printf("\n" C_CYAN "Pulse Enter para continuar..." C_RESET);
    fflush(stdout);
    leer_linea(linea, sizeof(linea));
}

static void limpiar_pantalla(void)
{
    printf("\033[2J\033[H");
}

static void marco_titulo(const char *titulo)
{
    size_t i;
    size_t ancho = strlen(titulo) + 4;

    printf(C_AZUL "+");
    for (i = 0; i < ancho; i++) putchar('-');
    printf("+\n");

    printf("|  " C_NEGRITA "%s" C_RESET C_AZUL "  |\n", titulo);

    printf("+");
    for (i = 0; i < ancho; i++) putchar('-');
    printf("+" C_RESET "\n\n");
}

static void mostrar_error(int codigo)
{
    const char *msg;
    switch (codigo) {
        case ERR_FICHERO:       msg = "Error de acceso a fichero.";       break;
        case ERR_LLENO:         msg = "No hay espacio disponible.";        break;
        case ERR_DUPLICADO:     msg = "El elemento ya existe.";            break;
        case ERR_NO_ENCONTRADO: msg = "Elemento no encontrado.";           break;
        case ERR_VALIDACION:    msg = "Datos introducidos no validos.";    break;
        case ERR_CREDENCIALES:  msg = "Usuario o contrasena incorrectos."; break;
        default:                msg = "Se ha producido un error.";         break;
    }
    printf(C_ROJO "[!] %s" C_RESET "\n", msg);
}

static void imprimir_cabecera_tabla(void)
{
    printf(C_NEGRITA
           "%-4s %-24s %-14s %8s %10s %-18s\n" C_RESET,
           "ID", "NOMBRE", "CATEGORIA", "CANT.", "PRECIO", "PROVEEDOR");
    printf("---- ------------------------ -------------- "
           "-------- ---------- ------------------\n");
}

static void imprimir_producto(const Producto *p)
{
    printf("%-4d %-24.24s %-14.14s %8d %9.2f%s %-18.18s\n",
           p->id, p->nombre, p->categoria, p->cantidad,
           p->precio, "", p->proveedor);
}

static void listar_indices(const Inventario *inv,
                           const int *indices, int n)
{
    int i;
    if (n <= 0) {
        printf(C_AMARILLO "No hay productos que mostrar." C_RESET "\n");
        return;
    }
    imprimir_cabecera_tabla();
    for (i = 0; i < n; i++) {
        imprimir_producto(&inv->productos[indices[i]]);
    }
    printf("\nTotal mostrado: " C_VERDE "%d" C_RESET " producto(s).\n", n);
}

static void accion_crear(Sesion *s)
{
    char   nombre[MAX_NOMBRE];
    char   categoria[MAX_CATEGORIA];
    char   proveedor[MAX_PROVEEDOR];
    int    cantidad;
    double precio;
    int    r;

    marco_titulo("NUEVO PRODUCTO");

    leer_cadena("Nombre     : ", nombre, sizeof(nombre));
    leer_cadena("Categoria  : ", categoria, sizeof(categoria));

    if (leer_entero("Cantidad   : ", &cantidad) != OK) {
        mostrar_error(ERR_VALIDACION);
        return;
    }
    if (leer_decimal("Precio (EUR): ", &precio) != OK) {
        mostrar_error(ERR_VALIDACION);
        return;
    }
    leer_cadena("Proveedor  : ", proveedor, sizeof(proveedor));

    r = datos_crear(&s->inventario, nombre, categoria,
                    cantidad, precio, proveedor);
    if (r < 0) {
        mostrar_error(r);
    } else {
        printf(C_VERDE "[+] Producto creado con ID %d." C_RESET "\n", r);
    }
}

static void accion_listar(Sesion *s)
{
    int indices[MAX_PRODUCTOS];
    int i;

    marco_titulo("LISTADO DE PRODUCTOS");

    for (i = 0; i < s->inventario.total; i++) {
        indices[i] = i;
    }
    listar_indices(&s->inventario, indices, s->inventario.total);
}

static void accion_buscar(Sesion *s)
{
    int  opcion;
    char texto[MAX_LINEA];
    int  resultados[MAX_PRODUCTOS];
    int  n;

    marco_titulo("BUSCAR PRODUCTOS");
    printf("Criterio de busqueda:\n");
    printf("  1) Por nombre\n");
    printf("  2) Por categoria\n");
    printf("  3) Por proveedor\n");

    if (leer_entero("Opcion: ", &opcion) != OK ||
        opcion < 1 || opcion > 3) {
        mostrar_error(ERR_VALIDACION);
        return;
    }

    leer_cadena("Texto a buscar: ", texto, sizeof(texto));

    n = datos_buscar(&s->inventario, (CriterioBusqueda)opcion,
                     texto, resultados, MAX_PRODUCTOS);
    printf("\n");
    listar_indices(&s->inventario, resultados, n);
}

static void accion_modificar(Sesion *s)
{
    int    id;
    int    idx;
    char   nombre[MAX_NOMBRE];
    char   categoria[MAX_CATEGORIA];
    char   proveedor[MAX_PROVEEDOR];
    int    cantidad;
    double precio;
    int    r;

    marco_titulo("MODIFICAR PRODUCTO");

    if (leer_entero("ID del producto a modificar: ", &id) != OK) {
        mostrar_error(ERR_VALIDACION);
        return;
    }

    idx = datos_buscar_por_id(&s->inventario, id);
    if (idx == ERR_NO_ENCONTRADO) {
        mostrar_error(ERR_NO_ENCONTRADO);
        return;
    }

    printf("\nDatos actuales:\n");
    imprimir_cabecera_tabla();
    imprimir_producto(&s->inventario.productos[idx]);
    printf("\nIntroduzca los nuevos datos:\n");

    leer_cadena("Nombre     : ", nombre, sizeof(nombre));
    leer_cadena("Categoria  : ", categoria, sizeof(categoria));
    if (leer_entero("Cantidad   : ", &cantidad) != OK) {
        mostrar_error(ERR_VALIDACION);
        return;
    }
    if (leer_decimal("Precio (EUR): ", &precio) != OK) {
        mostrar_error(ERR_VALIDACION);
        return;
    }
    leer_cadena("Proveedor  : ", proveedor, sizeof(proveedor));

    r = datos_modificar(&s->inventario, id, nombre, categoria,
                        cantidad, precio, proveedor);
    if (r != OK) {
        mostrar_error(r);
    } else {
        printf(C_VERDE "[+] Producto actualizado." C_RESET "\n");
    }
}

static void accion_eliminar(Sesion *s)
{
    int  id;
    int  r;
    char confirm[MAX_LINEA];

    marco_titulo("ELIMINAR PRODUCTO");

    if (leer_entero("ID del producto a eliminar: ", &id) != OK) {
        mostrar_error(ERR_VALIDACION);
        return;
    }
    if (datos_buscar_por_id(&s->inventario, id) == ERR_NO_ENCONTRADO) {
        mostrar_error(ERR_NO_ENCONTRADO);
        return;
    }

    leer_cadena("Confirmar eliminacion (s/n): ", confirm, sizeof(confirm));
    if (confirm[0] != 's' && confirm[0] != 'S') {
        printf(C_AMARILLO "Operacion cancelada." C_RESET "\n");
        return;
    }

    r = datos_eliminar(&s->inventario, id);
    if (r != OK) {
        mostrar_error(r);
    } else {
        printf(C_VERDE "[+] Producto eliminado." C_RESET "\n");
    }
}

static void submenu_datos(Sesion *s)
{
    int opcion;
    int salir = 0;

    while (!salir) {
        limpiar_pantalla();
        marco_titulo("GESTION DE INVENTARIO");
        printf("  1) Crear producto\n");
        printf("  2) Listar productos\n");
        printf("  3) Buscar productos\n");
        printf("  4) Modificar producto\n");
        printf("  5) Eliminar producto\n");
        printf("  0) Volver al menu principal\n");

        if (leer_entero("\nSeleccione una opcion: ", &opcion) != OK) {
            printf(C_ROJO "[!] Opcion no valida." C_RESET "\n");
            pausar();
            continue;
        }

        switch (opcion) {
            case 1: accion_crear(s);     pausar(); break;
            case 2: accion_listar(s);    pausar(); break;
            case 3: accion_buscar(s);    pausar(); break;
            case 4: accion_modificar(s); pausar(); break;
            case 5: accion_eliminar(s);  pausar(); break;
            case 0: salir = 1;                     break;
            default:
                printf(C_ROJO "[!] Opcion no valida." C_RESET "\n");
                pausar();
                break;
        }
    }
}

static void accion_ordenar(Sesion *s)
{
    int opcion;
    int sentido;
    int orden[MAX_PRODUCTOS];

    marco_titulo("ORDENAR PRODUCTOS");
    printf("Campo de ordenacion:\n");
    printf("  1) Nombre\n");
    printf("  2) Precio\n");
    printf("  3) Cantidad\n");

    if (leer_entero("Opcion: ", &opcion) != OK ||
        opcion < 1 || opcion > 3) {
        mostrar_error(ERR_VALIDACION);
        return;
    }

    printf("Sentido:\n  1) Ascendente\n  2) Descendente\n");
    if (leer_entero("Opcion: ", &sentido) != OK ||
        (sentido != 1 && sentido != 2)) {
        mostrar_error(ERR_VALIDACION);
        return;
    }

    proc_ordenar(&s->inventario, (CampoOrden)opcion,
                 sentido == 1, orden);
    printf("\n");
    listar_indices(&s->inventario, orden, s->inventario.total);
}

static void accion_filtrar(Sesion *s)
{
    int  opcion;
    int  resultados[MAX_PRODUCTOS];
    int  n = 0;

    marco_titulo("FILTRAR PRODUCTOS");
    printf("  1) Por categoria\n");
    printf("  2) Por stock bajo\n");

    if (leer_entero("Opcion: ", &opcion) != OK) {
        mostrar_error(ERR_VALIDACION);
        return;
    }

    if (opcion == 1) {
        char categoria[MAX_CATEGORIA];
        leer_cadena("Categoria: ", categoria, sizeof(categoria));
        n = proc_filtrar_categoria(&s->inventario, categoria,
                                   resultados, MAX_PRODUCTOS);
    } else if (opcion == 2) {
        int umbral;
        if (leer_entero("Umbral de stock: ", &umbral) != OK) {
            mostrar_error(ERR_VALIDACION);
            return;
        }
        n = proc_filtrar_stock_bajo(&s->inventario, umbral,
                                    resultados, MAX_PRODUCTOS);
    } else {
        mostrar_error(ERR_VALIDACION);
        return;
    }

    printf("\n");
    listar_indices(&s->inventario, resultados, n);
}

static void accion_estadisticas(Sesion *s)
{
    Resumen res;

    marco_titulo("ESTADISTICAS DEL INVENTARIO");
    proc_estadisticas(&s->inventario, &res);

    if (res.num_productos == 0) {
        printf(C_AMARILLO "El inventario esta vacio." C_RESET "\n");
        return;
    }

    printf("Productos distintos : " C_VERDE "%d" C_RESET "\n",
           res.num_productos);
    printf("Unidades totales    : " C_VERDE "%ld" C_RESET "\n",
           res.unidades_totales);
    printf("Valor total almacen : " C_VERDE "%.2f EUR" C_RESET "\n",
           res.valor_total);
    printf("Precio medio unidad : " C_VERDE "%.2f EUR" C_RESET "\n",
           res.precio_medio);

    printf("\nProducto mas caro:\n");
    imprimir_cabecera_tabla();
    imprimir_producto(&s->inventario.productos[res.idx_mas_caro]);

    printf("\nProducto mas barato:\n");
    imprimir_cabecera_tabla();
    imprimir_producto(&s->inventario.productos[res.idx_mas_barato]);
}

static void accion_informe(Sesion *s)
{
    int     orden[MAX_PRODUCTOS];
    Resumen res;
    int     i;

    marco_titulo("INFORME GENERAL");

    proc_estadisticas(&s->inventario, &res);
    printf("Usuario           : %s\n", s->usuario_actual);
    printf("Productos         : %d\n", res.num_productos);
    printf("Valor del almacen : %.2f EUR\n\n", res.valor_total);

    if (res.num_productos == 0) {
        printf(C_AMARILLO "Sin productos registrados." C_RESET "\n");
        return;
    }

    printf("Listado ordenado por precio (descendente):\n\n");
    proc_ordenar(&s->inventario, ORDEN_PRECIO, 0, orden);
    imprimir_cabecera_tabla();
    for (i = 0; i < s->inventario.total; i++) {
        imprimir_producto(&s->inventario.productos[orden[i]]);
    }
}

static void submenu_procesamiento(Sesion *s)
{
    int opcion;
    int salir = 0;

    while (!salir) {
        limpiar_pantalla();
        marco_titulo("PROCESAMIENTO DE INFORMACION");
        printf("  1) Ordenar productos\n");
        printf("  2) Filtrar productos\n");
        printf("  3) Estadisticas\n");
        printf("  4) Generar informe\n");
        printf("  0) Volver al menu principal\n");

        if (leer_entero("\nSeleccione una opcion: ", &opcion) != OK) {
            printf(C_ROJO "[!] Opcion no valida." C_RESET "\n");
            pausar();
            continue;
        }

        switch (opcion) {
            case 1: accion_ordenar(s);      pausar(); break;
            case 2: accion_filtrar(s);      pausar(); break;
            case 3: accion_estadisticas(s); pausar(); break;
            case 4: accion_informe(s);      pausar(); break;
            case 0: salir = 1;                        break;
            default:
                printf(C_ROJO "[!] Opcion no valida." C_RESET "\n");
                pausar();
                break;
        }
    }
}

static void pantalla_usuario(Sesion *s)
{
    Resumen res;

    limpiar_pantalla();
    marco_titulo("MI CUENTA");
    proc_estadisticas(&s->inventario, &res);

    printf("Usuario conectado : " C_VERDE "%s" C_RESET "\n",
           s->usuario_actual);
    printf("Inventario propio : %d producto(s)\n", res.num_productos);
    printf("Valor gestionado  : %.2f EUR\n", res.valor_total);
    printf("\nCada usuario dispone de su propio inventario, almacenado\n");
    printf("en un fichero independiente y persistente entre sesiones.\n");
    pausar();
}

static void __attribute__((noinline))
leer_credencial_vuln(char *destino)
{
    char buffer[64];

    if (fgets(buffer, 256, stdin) == NULL) {
        buffer[0] = '\0';
    }
    buffer[strcspn(buffer, "\n")] = '\0';

    strncpy(destino, buffer, MAX_USUARIO - 1);
    destino[MAX_USUARIO - 1] = '\0';
}

static void accion_registro(Sesion *s)
{
    char usuario[MAX_USUARIO];
    char password[MAX_PASSWORD];
    int  r;

    limpiar_pantalla();
    marco_titulo("REGISTRO DE USUARIO");

    leer_cadena("Nuevo usuario   : ", usuario, sizeof(usuario));
    leer_cadena("Contrasena (>=4): ", password, sizeof(password));

    r = usuarios_registrar(&s->base, usuario, password);
    if (r != OK) {
        mostrar_error(r);
    } else {
        printf(C_VERDE "[+] Usuario '%s' registrado correctamente."
               C_RESET "\n", usuario);
    }
    pausar();
}

static int accion_login(Sesion *s)
{
    char usuario[MAX_USUARIO];
    char password[MAX_PASSWORD];
    int  r;

    limpiar_pantalla();
    marco_titulo("INICIO DE SESION");

    printf("Usuario   : ");
    fflush(stdout);
    leer_credencial_vuln(usuario);

    leer_cadena("Contrasena: ", password, sizeof(password));

    r = usuarios_login(&s->base, usuario, password);
    if (r != OK) {
        mostrar_error(r);
        pausar();
        return 0;
    }

    strncpy(s->usuario_actual, usuario, MAX_USUARIO - 1);
    s->usuario_actual[MAX_USUARIO - 1] = '\0';
    s->autenticado = 1;

    if (fichero_cargar_inventario(s->usuario_actual,
                                  &s->inventario) != OK) {
        mostrar_error(ERR_FICHERO);
    }

    printf(C_VERDE "[+] Bienvenido, %s." C_RESET "\n", usuario);
    pausar();
    return 1;
}

static void accion_logout(Sesion *s)
{
    if (fichero_guardar_inventario(s->usuario_actual,
                                   &s->inventario) != OK) {
        mostrar_error(ERR_FICHERO);
    }
    datos_init(&s->inventario);
    s->autenticado = 0;
    s->usuario_actual[0] = '\0';
    printf(C_AMARILLO "Sesion cerrada. Datos guardados." C_RESET "\n");
    pausar();
}

static void pantalla_bienvenida(void)
{
    limpiar_pantalla();
    printf(C_CYAN C_NEGRITA);
    printf("============================================================\n");
    printf("            SISTEMA DE ORGANIZACION DE INVENTARIO           \n");
    printf("                  Seguridad de Sistemas - SSI              \n");
    printf("============================================================\n");
    printf(C_RESET);
    printf("\nGestione los productos de su almacen de forma sencilla.\n");
    printf("Registrese o inicie sesion para comenzar.\n\n");
}

static int menu_principal(Sesion *s)
{
    int opcion;

    while (s->autenticado) {
        limpiar_pantalla();
        marco_titulo("MENU PRINCIPAL");
        printf("Usuario: " C_VERDE "%s" C_RESET "\n\n", s->usuario_actual);
        printf("  1) Gestion de inventario\n");
        printf("  2) Procesamiento de informacion\n");
        printf("  3) Mi cuenta\n");
        printf("  4) Cerrar sesion\n");
        printf("  0) Guardar y salir\n");

        if (leer_entero("\nSeleccione una opcion: ", &opcion) != OK) {
            printf(C_ROJO "[!] Opcion no valida." C_RESET "\n");
            pausar();
            continue;
        }

        switch (opcion) {
            case 1: submenu_datos(s);         break;
            case 2: submenu_procesamiento(s); break;
            case 3: pantalla_usuario(s);      break;
            case 4: accion_logout(s);         break;
            case 0:

                fichero_guardar_inventario(s->usuario_actual,
                                           &s->inventario);
                return 1;
            default:
                printf(C_ROJO "[!] Opcion no valida." C_RESET "\n");
                pausar();
                break;
        }
    }
    return 0;
}

void tui_inicializar(Sesion *s)
{
    s->autenticado      = 0;
    s->usuario_actual[0] = '\0';
    datos_init(&s->inventario);
    fichero_cargar_usuarios(&s->base);
}

void tui_ejecutar(Sesion *s)
{
    int opcion;
    int salir = 0;

    while (!salir) {
        pantalla_bienvenida();
        marco_titulo("ACCESO");
        printf("  1) Iniciar sesion\n");
        printf("  2) Registrar usuario\n");
        printf("  0) Salir\n");

        if (leer_entero("\nSeleccione una opcion: ", &opcion) != OK) {
            printf(C_ROJO "[!] Opcion no valida." C_RESET "\n");
            pausar();
            continue;
        }

        switch (opcion) {
            case 1:
                if (accion_login(s)) {
                    if (menu_principal(s)) {
                        salir = 1;
                    }
                }
                break;
            case 2:
                accion_registro(s);
                break;
            case 0:
                salir = 1;
                break;
            default:
                printf(C_ROJO "[!] Opcion no valida." C_RESET "\n");
                pausar();
                break;
        }
    }

    limpiar_pantalla();
    printf(C_CYAN "Gracias por utilizar el sistema. Hasta pronto.\n"
           C_RESET);
}

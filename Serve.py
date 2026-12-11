#!/usr/bin/env python3
# -*- coding: utf-8 -*-
# Equivalente minimo a:  socat TCP-LISTEN:PUERTO,reuseaddr,fork EXEC:./telnetd.bin
# Sirve el binario por TCP para poder depurar el exploit en local.
#   Uso:  python3 serve.py [PUERTO]   (por defecto 9999)
import socket, subprocess, os, sys

PORT   = int(sys.argv[1]) if len(sys.argv) > 1 else 9999
BINARY = "./telnetd.bin"

srv = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
srv.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
srv.bind(("0.0.0.0", PORT))
srv.listen(16)
print("[serve] escuchando en 0.0.0.0:%d  ->  %s" % (PORT, BINARY), flush=True)

while True:
    conn, addr = srv.accept()
    print("[serve] conexion de %s:%d" % addr, flush=True)
    if os.fork() == 0:                       # hijo: conecta el socket al binario
        srv.close()
        fd = conn.fileno()
        os.dup2(fd, 0); os.dup2(fd, 1); os.dup2(fd, 2)
        os.execv(BINARY, [BINARY])           # reemplaza el proceso por el binario
        os._exit(1)
    conn.close()                             # padre: sigue aceptando

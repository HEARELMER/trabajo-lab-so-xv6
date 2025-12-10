// Created by jesus on 17/10/25
#include "types.h"
#include "stat.h"
#include "user.h"

char buf[512];

// Función para leer y mostrar contenido de un archivo o entrada estándar
void
ucat(int fd)
{
    int n;
    while((n = read(fd, buf, sizeof(buf))) > 0) {
        if(write(1, buf, n) != n){
            printf(1, "ucat: error al escribir en salida\n");
            exit();
        }
    }
    if(n < 0){
        printf(1, "ucat: error al leer el archivo\n");
        exit();
    }
}

int
main(int argc, char *argv[])
{
    int fd, i;

    // Si no hay argumentos, leer desde la entrada estándar (para pipes o redirección)
    if(argc <= 1){
        ucat(0); // 0 = stdin
        exit();
    }

    // Recorre los archivos pasados como argumentos
    for(i = 1; i < argc; i++){
        if((fd = open(argv[i], 0)) < 0){
            printf(1, "ucat: no se pudo abrir %s\n", argv[i]);
            exit();
        }
        ucat(fd);
        close(fd);
    }

    exit();
}

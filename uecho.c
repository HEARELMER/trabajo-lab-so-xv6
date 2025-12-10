//
// Created by jesus on 17/10/25.
//
#include "types.h"
#include "stat.h"
#include "user.h"

int
main(int argc, char *argv[])
{
    int i;

    // Si no hay argumentos, muestra un mensaje por defecto
    if(argc == 1){
        printf(1, "Uso: uecho [texto]\n");
        exit();
    }

    // Imprime cada argumento separado por espacio
    for(i = 1; i < argc; i++){
        printf(1, "%s", argv[i]);
        if(i + 1 < argc)
            printf(1, " "); // separador entre palabras
    }

    // Imprime una nueva línea al final
    printf(1, "\n");
    exit();
}

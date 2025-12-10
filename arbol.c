#include "types.h"
#include "stat.h"
#include "user.h"

void crear_arbol(int nivel, int max_nivel) {
    if (nivel > max_nivel)
        return;

    printf(1, "Proceso PID=%d, Nivel=%d, PPID=%d\n", getpid(), nivel, getppid());

    int pid1, pid2;

    if (nivel < max_nivel) {
        pid1 = fork();
        if (pid1 == 0) {
            crear_arbol(nivel + 1, max_nivel);
            exit();
        }

        pid2 = fork();
        if (pid2 == 0) {
            crear_arbol(nivel + 1, max_nivel);
            exit();
        }

        wait();  // Esperar al primer hijo
        wait();  // Esperar al segundo hijo
    }
}

int main(void) {
    printf(1, "=== Árbol de procesos en xv6 ===\n");
    crear_arbol(1, 3); // hasta el 3
    exit();
}

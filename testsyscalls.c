#include "types.h"
#include "stat.h"
#include "user.h"

int
main(int argc, char *argv[])
{
    int pid, ppid;
    int pers, c1, c2, c3;
    int child;

    printf(1, "=== Prueba de syscalls personalizadas ===\n");

    pers = getpersonalizado();
    printf(1, "[PADRE] getpersonalizado() = %d\n", pers);

    // getcount: debe incrementarse con cada invocación global
    c1 = getcount();
    c2 = getcount();
    printf(1, "[PADRE] getcount() -> c1=%d, c2=%d (c2 debe ser c1+1)\n", c1, c2);

    // getppid en el padre (debería ser el init u otro)
    ppid = getppid();
    pid  = getpid();
    printf(1, "[PADRE] pid=%d, ppid=%d\n", pid, ppid);

    // fork y verificación en hijo y padre
    child = fork();
    if(child < 0){
        printf(1, "Error: fork fallo.\n");
        exit();
    }

    if(child == 0){
        // Hijo
        int h_pid  = getpid();
        int h_ppid = getppid();
        int h_cnt  = getcount();
        printf(1, "[HIJO ] pid=%d, ppid=%d, getcount()=%d\n", h_pid, h_ppid, h_cnt);
        exit();
    } else {
        // Padre
        wait(); // esperar a que termine el hijo
        c3 = getcount();
        printf(1, "[PADRE] getcount() tras hijo = %d\n", c3);
        printf(1, "=== Fin de pruebas ===\n");
        exit();
    }
}

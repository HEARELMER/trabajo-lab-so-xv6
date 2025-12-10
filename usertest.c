#include "types.h"
#include "stat.h"
#include "user.h"

// Define un proceso hijo para que pueda ser matado por el padre
void child_process() {
    int current_uid = getuid();
    printf(1, "Child %d started with UID: %d\n", getpid(), current_uid);

    // Este hijo simplemente duerme.
    // El padre intentará matarlo después.
    sleep(100);

    // Si llega aquí, significa que no fue matado por la restricción.
    printf(1, "Child %d finished running.\n", getpid());
    exit();
}

void test_security() {
    int pid_child;
    // La variable 'status' ya no es necesaria, pero la dejamos para referencia.
    // int status;

    printf(1, "--- Test de Control de Acceso ---\n");
    printf(1, "Parent Process PID: %d, Initial UID: %d\n\n", getpid(), getuid());

    // ----------------------------------------------------
    // ESCENARIO 1: Admin (UID 0) intenta matar a otro proceso (UID 0)
    // Debería tener éxito.
    // ----------------------------------------------------

    pid_child = fork();
    if (pid_child == 0) {
        // Hijo: Se ejecuta con UID 0 (heredado)
        child_process();
    } else if (pid_child > 0) {
        // Padre (UID 0): Espera 1 segundo y mata al hijo.
        sleep(10);
        printf(1, "Admin (UID 0) killing Child %d...\n", pid_child);
        if (kill(pid_child) == 0) {
            printf(1, "SUCCESS: Admin killed Child %d.\n", pid_child);
            wait(); // <--- CORRECCIÓN 1
        } else {
            printf(1, "ERROR: Admin failed to kill Child %d.\n", pid_child);
            wait(); // <--- CORRECCIÓN 2
        }
    }

    // ----------------------------------------------------
    // ESCENARIO 2: Usuario (UID 1) intenta matar a Admin (UID 0)
    // Debería fallar (Access Denied).
    // ----------------------------------------------------

    printf(1, "\nSetting Parent UID to 1 (Normal User)...\n");
    setuid(1);
    printf(1, "New Parent UID: %d\n", getuid());

    pid_child = fork();
    if (pid_child == 0) {
        // Hijo: Conserva el UID 1 del padre.
        child_process();
    } else if (pid_child > 0) {
        // Padre (UID 1): Intenta matar al primer proceso (PID 1 - init/shell original, UID 0).
        sleep(10);

        printf(1, "User (UID 1) attempting to kill Init (PID 1)...\n");
        if (kill(1) == -1) {
            printf(1, "SUCCESS: User (UID 1) was DENIED access to kill PID 1 (UID 0).\n");
        } else {
            printf(1, "FAILURE: User (UID 1) managed to kill PID 1! (ERROR IN SECURITY)\n");
        }

        // Matar al hijo para limpiar
        kill(pid_child);
        wait(); // <--- CORRECCIÓN 3
    }
}

int main(void) {
    test_security();
    exit();
}
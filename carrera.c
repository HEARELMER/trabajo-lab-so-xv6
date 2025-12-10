#include "types.h"
#include "stat.h"
#include "user.h"

int main(void) {
  int num_competidores = 5;
  int i, j;
  int pid, ganador;

  printf(1, "=== Simulador de competencia ===\n");

  // Crear 5 procesos competidores
  for (i = 0; i < num_competidores; i++) {
    pid = fork();

    if (pid < 0) {
      printf(1, "Error al crear proceso\n");
      exit();
    }

    if (pid == 0) {
      int limite = (i + 1) * 10000000; // Cada hijo cuenta hasta un número distinto
      for (j = 0; j < limite; j++) {
        if (j % (limite / 3) == 0) {
          printf(1, "Competidor %d (PID=%d) sigue corriendo...\n", i + 1, getpid());
        }
      }
      printf(1, "Competidor %d (PID=%d) terminó la carrera.\n", i + 1, getpid());
      exit();
    }
  }

  // El padre detecta quién termina primero
  ganador = wait(); // retorna el PID del primer hijo que termina
  printf(1, "\nEl ganador es el proceso con PID=%d\n", ganador);

  // Esperar al resto
  while (wait() > 0);

  printf(1, "Todos los competidores han terminado.\n");
  exit();
}

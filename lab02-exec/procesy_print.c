/* procesy_print */
// Program wypisuje ID wlasnych procesow

#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>

void wypiszProcesy(){
	printf("\n(UID): %d  (GID): %d  (PID): %d  (PPID): %d  (PGID): %d", getuid(), getgid(), getpid(), getppid(), getpgrp());
}

int main(){
	wypiszProcesy();

  return 0;
}

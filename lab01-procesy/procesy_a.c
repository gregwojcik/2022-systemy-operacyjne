/* procesy_a
	program wypisuje procesy UID, GID, PID, PPID i PGID */

#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>

void wypiszProcesy(){
	printf("\n(UID)  : %d\n(GID)  : %d\n(PID)  : %d\n(PPID) : %d\n(PGID) : %d\n\n", getuid(), getgid(), getpid(), getppid(), getpgrp());
}
int main(){

	wypiszProcesy();	

  return 0;
}

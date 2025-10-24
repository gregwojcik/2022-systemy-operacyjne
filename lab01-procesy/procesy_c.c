/* procesy_c
	program tworzy procesy potomne. Funkcja sleep sprawia ze proces macierzysty konczy sie jako pierwszy a potomne zostaja osierocone*/

#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>

void wypiszProcesy(){
	printf("\n(UID)  : %d  (GID)  : %d  (PID)  : %d  (PPID) : %d  (PGID) : %d\n", getuid(), getgid(), getpid(), getppid(), getpgrp());
}

int main(){

	int i;

	printf("\nProces macierzysty :");
	wypiszProcesy();
	printf("\n--------------------------------------------------------------------------\n");

	for(i=1; i<=3; i++){

		switch (fork()){

			case -1:
				perror("fork error");
				exit(1);
				break;

			case 0:
				sleep(3);
				printf("\nProces potomny %d rzedu : ", i);
				wypiszProcesy();		
				break;	
			
			default:
				break;
		};
	}
	
  return 0;
}

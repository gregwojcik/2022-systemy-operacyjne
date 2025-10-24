/* procesy_d
	program grupujacy procesy pokoleniami od najstarszych do najmlodszych*/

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
				printf("\nProces potomny %d rzedu : ", i);
				wypiszProcesy();
				sleep(2);	
				break;
			
			default:
				//sleep(3);
				break;
		};
	}
  
	sleep(4);

  return 0;
}

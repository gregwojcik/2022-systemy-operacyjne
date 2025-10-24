/* procesy_b
	program tworzy procesy potomne i wypisuje UID, GID, PID, PPID i PGID */

#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>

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
				break;	
			
			default:
				if(wait(0)==-1){
					perror("wait error");
					exit(1);
				}
				break;
		};
	}
  
  return 0;
}

//systemd(1463)

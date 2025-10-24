/* procesy_exec.c */
// Program wypisuje ID procesu macierzystego. Uzywajac funkcji fork() tworzy procesy potomne. Dla kazdego procesu potomnego za pomoca funkcji execlp() uruchamiany jest program procesy_print().c

#include <stdio.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdlib.h>

#define PATH "./"

void wypiszProcesy(){
	printf("\n(UID): %d  (GID): %d  (PID): %d  (PPID): %d  (PGID): %d\n", getuid(), getgid(), getpid(), getppid(), getpgrp());
}

int main(int argc, char *argv[]){

	if(argc != 2){
		perror("not enough arguments for function main()");
		exit(1);
	}

	char pathName[40];
	sprintf(pathName, "%s%s", PATH, argv[1]);

	int i;

	printf("\nProces macierzysty :");
	wypiszProcesy();
	printf("\n--------------------------------------------------------------------\n");

	for(i=1; i<=3; i++){

		switch (fork()){

			//error
			case -1:
				perror("fork error");
				exit(1);
				break;

			//proces potomny
			case 0:	
				if(execlp(pathName, argv[1], NULL) == -1){
					perror("execlp error");
					_exit(1);
				}
				break;	

			//proces macierzysty			
			default:
				if(wait(0) == -1){
					perror("wait error");
					exit(1);
				}
				break;
		};
	}

	printf("\n\n");
  
  return 0;
}

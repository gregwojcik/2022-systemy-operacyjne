// Autor : Grzegorz Wojcik				Data : 07.04.22r //
// Program sygnaly_c uruchamia program sygnaly_mid. Po sleep(2) wysyla
// poleceniem kill() sygnal do grupy procesow p PGID = pid

#define PATH "./"
#define _POSIX_C_SOURCE 200112L

#include <stdio.h>
// biblioteki obslugi procesow
#include <sys/types.h>
#include <unistd.h>
// biblioteki obslugi sygnalow
#include <signal.h>
// biblioteka funkcji exit
#include <stdlib.h>
// biblioteka string
#include <string.h>
// biblioteka wait
#include <sys/wait.h>

int main(int argc, char *argv[]){

	// czy poprawna ilosc arg funkcji main()
	if(argc!=6){
		perror("sygnaly_c : not right amount of arguments for function main(), !=6");
		exit(1);
	}
	
	int sigNum = atoi(argv[5]);

	char pathName_mid[30];
	sprintf(pathName_mid, "%s%s", PATH, argv[1]);

	printf("-----------------------------------------------------------\n");
	printf("\n sygnaly_c --> PID : %d   PGID : %d\n", getpid(), getpgrp());


	int pid = fork();	

	switch (pid){

		// error
		case -1:

			perror(" fork error ");
			exit(1);
			break;
		
		// proces potomny sygnaly_mid
		case 0:
			// uruchamia program sygnaly_mid w procesie potomnym
			if(execlp(pathName_mid, argv[1], argv[2], argv[3], argv[4], argv[5], NULL) == -1){
				perror("execlp error");
				_exit(1);
			}
			break;

		// proces macierzysty sygnaly_c
		default:
			
			sleep(2);

			// wysyla sygnal do grupy procesow o PGID = pid
			if(kill(pid, 0) == -1){ perror("child processes doesn't exist, kill() error"); exit(1);}
			kill((-1)*pid, sigNum);
			printf("\n### sygnaly_c : send signal %d to process group %d", sigNum, pid);

			// czeka na proces potomny (sygnaly_mid)
			printf("\n### sygnaly_c : wait for any child process\n\n");
			if(wait(0) == -1){ perror("wait() error"); exit(1);}

			// konczy dzialanie programu
			printf("\n### sygnaly_c exit()\n\n");
			exit(0);
			
			break;
	};


return 0;
}

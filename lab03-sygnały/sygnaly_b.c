// Autor : Grzegorz Wojcik				Data : 31.03.22r //
// Program sygnaly_b uruchamia program sygnaly_a jako proces potomny
// i przesyla do niego sygnal poleceniem kill()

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
// biblioteka funkcji wait
#include <sys/wait.h>

int main(int argc, char *argv[]){

	if(argc != 4){
		perror("not right amount of arguments for function main(), !=4");
		exit(1);
	}

	char pathName[30];
	sprintf(pathName, "%s%s", PATH, argv[1]);

	int sigNum = atoi(argv[3]);

	int pid=fork();

	switch (pid){

		//error
		case -1:
			perror("fork error");
			exit(1);
			break;

		//proces potomny
		case 0:	

			printf("\n");

			if(execlp(pathName, argv[1], argv[2], argv[3], NULL) == -1){
				perror("execlp error");
				_exit(1);
			}
			break;

		//proces macierzysty			
		default:

			sleep(3);

			if(kill(pid, 0)==-1){
				perror("proces potomny nie istnieje. kill() error");
				exit(1);
			}
			
			printf("### sygnaly_b : send signal %d to process %d\n", sigNum, pid);
			kill(pid, sigNum);

			if(wait(0) == -1){
				perror("wait error");
				exit(1);
			}

			break;
	};

return 0;
}

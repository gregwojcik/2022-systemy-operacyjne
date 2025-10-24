// Autor : Grzegorz Wojcik				Data : 07.04.22r //
// Program sygnaly_mid uruchamia kilkukrotnie program sygnaly_a. Po jego
// zakonczeniu wypisuje status wait()

#define PATH "./"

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
	if(argc!=5){
		perror("sygnaly_mid : not right amount of arguments for function main(), !=5");
		exit(1);
	}


	// ustawienie PGID
	if(setpgid(0,0) == -1){ perror("setpgid() error"); exit(1);}
	printf("\n sygnaly_mid --> PID : %d   PGID : %d\n\n", getpid(), getpgrp());

	// ignorowanie sygnalu
	int sigNum = atoi(argv[4]);
	if (signal(sigNum, SIG_IGN)==SIG_ERR) {
		printf(" Problem z %d", sigNum);
	}


	// sciezka dostepu do sygnaly_a
	char pathName_a[30];
	sprintf(pathName_a, "%s%s", PATH, argv[1]);

	// zmienne petli
	int i = 0;
	int ile_wywolan = atoi(argv[2]);

	// wywolanie sygnaly_a zaleznie od liczby wywolan argv[2]
	for(i=0; i<ile_wywolan; i++){

		switch(fork()){

			case -1:
				break;

			case 0:
				// wywolanie programu sygnaly_a w procesie potomnym
				if(execlp(pathName_a, argv[1], argv[3], argv[4], NULL) == -1){
					perror("execlp error");
					_exit(1);

				}
				break;

			default:

				break;

		};
	}
	sleep(4);
	printf("\n");

	// czeka na procesy potomne sygnaly_a

	for(i=0; i<ile_wywolan; i++){
		int waitReport = wait(0);
		if(waitReport == -1){ perror("wait error"); exit(1);}
		else{ printf("### sygnaly_mid wait() returned value %d\n", waitReport); }
	}

	// konczy dzialanie sygnaly_mid
	printf("\n\n### sygnaly_mid exit()");
	//exit(0);

return 0;
}

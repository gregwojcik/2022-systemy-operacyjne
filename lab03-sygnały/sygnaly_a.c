// Autor : Grzegorz Wojcik				Data : 31.03.22r //
// Program sygnaly_a obluguje sygnaly wysylane z klawiatury lub terminala. 
// Przyjmuje parametry obslugi : SIG_DFL, SIG_IGN, oraz wlasna obluga.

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

void signalHandler(int sig){

	printf(" # Operacja : przechwytywanie sygnalu : %d\n", sig);
}

int main(int argc, char *argv[]){
	
	// czy poprawna ilosc arg funkcji main()
	if(argc!=3){
		perror("not right amount of arguments for function main(), !=3");
		exit(1);
	}

	//printf("\n argv[1]=%s argv[2]=%s\n", argv[1], argv[2]);
	

	// identyfikacja sygnalu argv[2]
	int sigNum = atoi(argv[2]);

	// numer PID
	printf(" sygnaly_a --> PID : %d   PGID : %d\n", getpid(), getpgrp());


	// deklaracje obslugi sygnalow zaleznie od argv[1] --> (parametru wykonania)
	if(strcmp(argv[1], "w") == 0){
		if (signal(sigNum, signalHandler)==SIG_ERR) {
			printf(" Problem z %d", sigNum);
		}
	}
	else if(strcmp(argv[1], "d") == 0){
		printf(" # Operacja : wykonanie sygnalu : %d\n\n", sigNum);
		if (signal(sigNum, SIG_DFL)==SIG_ERR) {
			printf(" Problem z %d", sigNum);
		}
	}
	else if(strcmp(argv[1], "i") == 0){
		printf(" # Operacja : ignorowanie sygnalu : %d\n\n", sigNum);
		if (signal(sigNum, SIG_IGN)==SIG_ERR) {
			printf(" Problem z %d", sigNum);
		}
	}
	else{
		printf("\n !!!Niepoprawny parametr argv[1], obslugiwane : w, d, i !!!\n\n");
		exit(1);
	} 


		// oczekiwanie na sygnal
		pause();

return 0;
}

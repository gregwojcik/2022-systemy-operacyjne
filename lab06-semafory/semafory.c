// Grzegorz Wojcik 12.05.2022
// Program realizujacy operacje na semaforach nazwanych.

#define PATH "./"
#define SEM_NAME "/semaforSO"
#define START_VALUE 1
#define FILE_NAME "numer.txt"

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>
#include <semaphore.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <signal.h>

#include "SemLib.h"


void koniec(){
	printf("\n koniec programu --> unlink()\n");
	semDelete(SEM_NAME);
}


void signalHandler(){
	exit(EXIT_FAILURE);
}


int main(int argc, char *argv[]){

	// atexit
	if (atexit(koniec) != 0){
		perror(" atexit error ");
		exit(1);
	}

	// obsluga sygnalu SIGINT
	if (signal(SIGINT, signalHandler)==SIG_ERR) {
		perror("problem z SIGINT");
	}


	// sciezka dostepu do wykluczanie.c
	char wykluczaniePath[20];
	sprintf(wykluczaniePath, "%s%s", PATH, argv[1]);

	// ile procesow potomnych
	char *ileWywolan = argv[2];
	int ileWywolanInt = atoi(argv[2]);
	char *ileSekcji = argv[3];
	int ileSekcjiInt = atoi(argv[3]);
	
	printf("\n\n wykluczanie : %s\n ile wywolan : %s\n ile sekcji : %s\n", wykluczaniePath, ileWywolan, ileSekcji);


	// tworzy plik numer.txt i wpisuje 0
	int plikDeskryptor = open(FILE_NAME, O_CREAT | O_WRONLY, 0644);
	if(plikDeskryptor == -1 ){ perror(" open(1) error "); exit(EXIT_FAILURE); }

	if(write(plikDeskryptor, "0", 1) == -1){ perror("write(1) error"); exit(EXIT_FAILURE); };

	if(close(plikDeskryptor) == -1 ){ perror(" close(1) error "); exit(EXIT_FAILURE); };


	// tworzy semafor nazwany
	sem_t *sem = semCreate(SEM_NAME, START_VALUE);
	
	// wartosc poczatkowa semafora
	int startValue;
	startValue = semGetValue(sem);

	printf("\n Semafor o nazwie %s, adresie %p zainicjalizowany z wartoscia : %d\n\n", SEM_NAME, (void*)sem, startValue);

	semClose(sem);


	// procesy potomne (tyle ile argv[2])
	int i=0;
	for(i=0; i<ileWywolanInt; i++){

		switch(fork()){

			case -1 :
				perror("fork error");
				exit(EXIT_FAILURE);
				break;

			case 0 :
				if(execlp(wykluczaniePath, argv[1], SEM_NAME, ileWywolan, ileSekcji, NULL) == -1 ){ perror(" execlp error "); _exit(EXIT_FAILURE); };		//err
				break;

			default :
				break;
		};
	}

	// czeka na WSZYSTKIE procesy potomne
	while(wait(NULL) > 0);

	// odczyt wyniku z pliku numer.txt
	char odczyt[5];
	if((plikDeskryptor = open(FILE_NAME, O_RDONLY, 0644)) == -1 ){ perror(" open(2) error "); exit(EXIT_FAILURE); };
	if(read(plikDeskryptor, odczyt, 5) == -1 ){ perror(" read error "); exit(EXIT_FAILURE); };
	if(close(plikDeskryptor) == -1 ){ perror(" close(1) error "); exit(EXIT_FAILURE); };

	int wynik = atoi(odczyt);

	printf("\n Wynik oczekiwany : %d , wynik otrzymany : %d\n", ileWywolanInt*ileSekcjiInt, wynik);

	return 0;
}
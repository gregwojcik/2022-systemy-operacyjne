// Grzegorz Wojcik 12.05.2022
// Program realizujacy problem wzajemnego wykluczania z wykorzystaniem semaforow POSIX.

#define FILE_NAME "numer.txt"

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>
#include <semaphore.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <time.h>

#include "SemLib.h"

int main(int argc, char *argv[]){

	// czy poprawna ilosc arg main()
	if(argc != 4){ perror("wrong amount arg of function main (!=3)"); _exit(1); }

	// ile wykonan sekcji krytycznej, oraz ile znakow odczytac/zapisac
	int sk = atoi(argv[3]);
	int wyw = atoi(argv[2]);

	int pwt = sk * wyw;
	int ileOdczytac = 1;

	while(pwt>=10){
		pwt = pwt/10;
		ileOdczytac++;
	}


	// losowy sleep
	srand(time(NULL)); // deklaracja funkcji srand() do losowego sleep()



	// SEKCJA KRYTYCZNA

	// otwieranie semafora
	sem_t *sem = semOpen(argv[1]);

	// potrzebne zmienne w chaosie
	int semValue=0;
	int i=1;
	int fileDes;
	char bufor[20];
	int wartosc=0;

	do{

		// wartosc semafora przed sekcja krytyczna
		semValue = semGetValue(sem);
		printf(" Proces : %d (%d) ||| semValueBEFORE : %d  |", getpid(), i, semValue);
		
		// sleep o randomowej dlugosci
		int rn = rand() % 40;
		sleep(0.1*rn);

		semOpusc(sem);

		// otwarcie, odczyt i zamkniecie pliku numert.txt
		fileDes = open(FILE_NAME, O_RDONLY, 0644);
		if( fileDes == -1 ){ perror(" open (1) error "); _exit(EXIT_FAILURE); }
		if(read(fileDes, bufor, ileOdczytac) == -1 ){ perror(" read (1) error "); _exit(EXIT_FAILURE); };
		if(close(fileDes) == -1 ){ perror(" close (1) error "); _exit(EXIT_FAILURE); };

		// inkrementacja o 1
		wartosc = atoi(bufor) + 1;
		sprintf(bufor, "%d", wartosc);
		printf("  wartosc : %s  ", bufor);

		// wartosc semafora w sekcji krytycznej
		semValue = semGetValue(sem);
		printf("|  semValueIN : %d\n", semValue);

		// sleep o randomowej dlugosci
		rn = rand() % 40;
		sleep(0.1*rn);

		// otwarcie, zapis i zamkniecie pliku numert.txt
		fileDes = open(FILE_NAME, O_WRONLY, 0644);
		if( fileDes == -1 ){ perror(" open (1) error "); _exit(EXIT_FAILURE); }
		if(write(fileDes, bufor, ileOdczytac) == -1 ){ perror(" write (1) error "); _exit(EXIT_FAILURE); };
		if(close(fileDes) == -1 ){ perror(" close (1) error "); _exit(EXIT_FAILURE); };

		semPodnies(sem);

		i++;

	}
	while(i<=sk);


	semClose(sem);


	return 0;
}

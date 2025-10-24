// autor : Grzegorz Wojcik
// data : 28.04.2022

// Program realizujacy problem producenta/konsumenta na potokach nazwanych.

#define PATH "./"

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
// open()
#include <sys/stat.h>
#include <fcntl.h>
// string
#include <string.h>
// FIFO
#include <sys/stat.h>
#include <sys/types.h>


int main(int argc, char *argv[]){

	// arg funkcji main
	if(argc != 5){ perror(" niepoprawna liczba arg main(), argc != 5, poprawna : ./$(EXEC_MAIN) dane.txt kopia.txt $(PRODUCENT).x $(KONSUMENT).x"); exit(1); }

	// tworzy sciezki dostepu do plikow
	char plikDane[20];
	char plikKopia[20];
	char producent[20];
	char konsument[20];

	sprintf(plikDane, "%s%s", PATH, argv[1]);
	sprintf(plikKopia, "%s%s", PATH, argv[2]);
	sprintf(producent, "%s%s", PATH, argv[3]);
	sprintf(konsument, "%s%s", PATH, argv[4]);

	// tworzy kolejke FIFO
	char *kolejkaFifo = "./kolejkaFifo";
	if(mkfifo(kolejkaFifo, 0644) == -1){ perror(" mkfifo() error "); exit(1); };

	// tworzy proces potomny
	switch(fork()){

		// error
		case -1:
		perror(" fork() error ");
		exit(1);

		// pr. potomny --> konsument
		case 0:
		if(execlp(konsument, argv[4], plikKopia, kolejkaFifo, NULL) == -1){ perror(" pr. potomny execlp() error "); exit(1); };

		// pr. macierzysty --> producent
		default:
		if(execlp(producent, argv[3], plikDane, kolejkaFifo, NULL) == -1){ perror(" pr. macierzysty execlp() error "); exit(1); };
	};

	return 0;
}
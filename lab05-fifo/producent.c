// program realizujacy operacje producenta

#define ILE_ZAPISAC 25 // ile zapisac do potoku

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
// time, srand
#include <time.h>
// biblioteka obslugi sygnalow
#include <signal.h>

void koniec(){
	if(unlink("kolejkaFifo") == -1){ perror(" unlink error "); };
	printf("\nremove fifo producent");
}

void signalHandler(){
	//if(unlink("kolejkaFifo")){ perror(" unlink error "); exit(1); };
	exit(0);
}

int main(int argc, char *argv[]){

	// arg funkcji main
	if(argc != 3){ perror(" niepoprawna liczba arg main(), argc != 3 "); exit(1); }

	if (atexit(koniec) != 0){
		perror(" atexit error ");
		exit(1);
	}

	// obsluga sygnalu SIGINT
	if (signal(SIGINT, signalHandler)==SIG_ERR) {
		printf(" Problem z SIGINT");
	}

	char *plikDane = argv[1];
	char *kolejkaFifo = argv[2];
	char bufor[ILE_ZAPISAC];
	int r;

	// deskryptory dane.txt i kolejki FIFO
	int daneDeskr = open(plikDane, O_RDONLY, 644);
	int kolejkaFifoDeskr = open(kolejkaFifo, O_WRONLY, 644);

	printf("\n"); // tylko estetyczne do wypisywania

	srand(time(NULL)); // deklaracja funkcji srand() do losowego sleep()

	while((r = read(daneDeskr, bufor, ILE_ZAPISAC)) != 0){

		// read() error
		if(r == -1){ perror(" producent read() error "); exit(1); }

		// sleep o randomowej dlugosci
		int rn = rand() % 50;
		sleep(0.1*rn);

		// wypisuje dane na STDOUT
		if(write(STDOUT_FILENO, " producent : ", 13) == -1){ perror(" write() error "); exit(1); };		
		if(write(STDOUT_FILENO, bufor, r) == -1){ perror(" producent STDOUT write() error "); exit(1); };
		printf(" r= %d\n", r);

		// zapisuje do potoku Fifo
		if(write(kolejkaFifoDeskr, bufor, r) == -1 ){ perror(" producent write() error "); exit(1); };
	}

	close(daneDeskr);
	close(kolejkaFifoDeskr);

	wait(0);

	//unlink(kolejkaFifo);



	printf("\n\n"); // tylko estetyczne do wypisywania

	_exit(0);

	//return 0;

}

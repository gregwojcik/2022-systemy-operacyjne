// program realizujacy operacje konsumenta

#define ILE_ODCZYTAC 16 // ile zapisac do potoku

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
	printf("\nremove fifo konsument");
}

void signalHandler(){
	if(unlink("kolejkaFifo")){ perror(" unlink error "); exit(1); };
	exit(1);
}

int main(int argc, char *argv[]){

	// arg funkcji main
	if(argc != 3){ perror(" niepoprawna liczba arg main(), argc != 3 "); exit(1); }

	// obsluga sygnalu SIG_INT
	if (signal(SIGINT, signalHandler)==SIG_ERR) {
		printf(" Problem z SIGINT");
	}

	char *plikKopia = argv[1];
	char *kolejkaFifo = argv[2];
	char bufor[ILE_ODCZYTAC];
	int r;

	// deskryptory kopia.txt i kolejki FIFO
	int kopiaDeskr = open(plikKopia, O_WRONLY, 644);
	int kolejkaFifoDeskr = open(kolejkaFifo, O_RDONLY, 644);

	printf("\n"); // tylko estetyczne do wypisywania

	srand(time(NULL)); // deklaracja funkcji srand() do losowego sleep()

	while((r = read(kolejkaFifoDeskr, bufor, ILE_ODCZYTAC)) > 0){

		// read() error
		if(r == -1){ perror(" konsument read() error "); exit(1); }

		// sleep o randomowej dlugosci
		int rn = rand() % 50;
		sleep(0.1*rn);

		// wypisuje dane na STDOUT
		if(write(STDOUT_FILENO, " konsument : ", 13) == -1){ perror(" write() error "); exit(1); };		
		if(write(STDOUT_FILENO, bufor, r) == -1){ perror(" konsument STDOUT write() error "); exit(1); };
		printf(" r= %d\n", r);

		// zapisuje do pliku kopia.txt
		if(write(kopiaDeskr, bufor, r) == -1 ){ perror(" konsument write() error "); exit(1); };
	}

	close(kopiaDeskr);
	close(kolejkaFifoDeskr);
	//unlink(kolejkaFifo);

	if (atexit(koniec) != 0){
		perror(" atexit error ");
		exit(1);
	}

	exit(0);

	//return 0;
}
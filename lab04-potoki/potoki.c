// autor : Grzegorz Wojcik
// data : 21.04.2022

// Program realizujacy problem producenta/konsumenta na potokach nienazwanych.

#define PATH "./"
#define ILE_ZAPISAC 55
#define ILE_ODCZYTAC 40

#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
// open()
#include <sys/stat.h>
#include <fcntl.h>
// string
#include <string.h>
// time, srand
#include <time.h>

int main (int argc, char *argv[]){

	// czy poprawna ilosc parametrow f. main()
	if(argc != 3){ perror("### Nieprawidlowa ilosc arg funkcji main. (argc != 3)"); exit(1); }

	// sciezka dostepu do plikow dane.txt i wynik.txt
	char plikDane[20];
	char plikKopia[20];
	sprintf( plikDane, "%s%s", PATH, argv[1]);
	sprintf( plikKopia, "%s%s", PATH, argv[2]);


	// deklaracja pipe z deskryptorami w stream[]
	int stream[2];
	if (pipe(stream) == -1){ perror(" pipe error : zwraca wartosc -1"); exit(1);}

	// kontrolne wypisanie deskryptorow
	printf("\n stream[0] : %d  stream[1] : %d\n", stream[0], stream[1]);

	// deklaracja funkcji srand() do losowego sleep()
	srand(time(NULL));


	switch(fork()){

	// obsluga bledow fork
	case -1 :
		perror("### fork error : zwraca wartosc -1 ");
		exit(1);
		break;

	// proces potomny --> KONSUMENT
	case 0 :
		close(stream[1]);
		int kopiaDes = open(plikKopia, O_WRONLY, 644);

		char buforOdczytu[ILE_ODCZYTAC];
		int o;
		
		do{
			// odczytuje dane z potoku PIPE
			o = read(stream[0], buforOdczytu, ILE_ODCZYTAC);

			// obsluga bledow read
			if(o == -1){perror("read error"); exit(1); }
			else if(o == 0){ break; }

			// sleep o randomowej dlugosci
			int rn = rand() % 5;
			sleep(rn);
			
			// wypisuje dane na STDOUT
			if(write(STDOUT_FILENO, " konsument : ", 13) == -1){ perror("write error"); exit(1); };
			if(write(STDOUT_FILENO, buforOdczytu, o) == -1){ perror("write error"); exit(1); };
			printf("  o=%d\n", o);

			// zapisuje dane ze strumienia do pliku
			if(write(kopiaDes, buforOdczytu, o) == -1){perror("write error"); exit(1); };

		} while(o > 0);

		close(stream[0]);
		close(kopiaDes);
		//exit(0);
	
		break;

	// proces macierzysty --> PRODUCENT
	default :

		close(stream[0]);
		int daneDes = open(plikDane, O_RDONLY, 644);

		char buforZapisu[ILE_ZAPISAC];
		int r;
	
		do{
			// czyta dane z pliku dane.txt
			r = read(daneDes, buforZapisu, ILE_ZAPISAC);
			
			// obsluga bledow read
			if(r == -1){perror("read error"); exit(1); }
			else if(r == 0){ break; }

			// sleep o randomowej dlugosci
			int rn = rand() % 5;
			sleep(rn);

			// wypisuje dane na STDOUT
			if(write(STDOUT_FILENO, " producent : ", 13) == -1){ perror("write error"); exit(1); };
			if(write(STDOUT_FILENO, buforZapisu, r) == -1){ perror("wrizete error"); exit(1); }
			printf("  r=%d\n",r);

			// przesyla dane do potoku PIPE
			if(write(stream[1], buforZapisu, r) == -1){ perror("write error"); exit(1); }
			
		}while(r > 0);

		printf("\n");

		close(stream[1]);
		close(daneDes);

		wait(0);

		break;

	}


return 0;

}

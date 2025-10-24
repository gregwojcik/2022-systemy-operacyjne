// Grzegorz Wojcik 26.05.2022
// Program realizujacy zadanie serwera. Oczekuje na dane, wykonuje dzialanie i odsyla wynik do klienta.

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include <sys/types.h>
#include <sys/stat.h>

// biblioteki obslugi kolejek komunikatow
#include <fcntl.h>
#include <mqueue.h>

// biblioteka obslugi sygnalow
#include <signal.h>

// wlasna biblioteka
#include "kolejki_library.h"


void koniec(){
	printf("\n koniec programu --> kolejka: %s unlink()\n", KOLEJKA_SERWER);
	//mq_unlink(KOLEJKA_SERWER);
	usunKolejke(KOLEJKA_SERWER);
}

void signalHandler(){
	exit(EXIT_FAILURE);
}


int main(){

	// atexit
	if (atexit(koniec) != 0){
		perror(" atexit(s) error ");
		exit(EXIT_FAILURE);
	}

	// obsluga sygnalu SIGINT
	if (signal(SIGINT, signalHandler)==SIG_ERR) {
		perror(" SIGINT(s) error ");
	}


	// tworzy kolejke komunikatow serwera
	mqd_t deskryptor_serwer;
	//if((deskryptor_serwer = mq_open(KOLEJKA_SERWER, O_CREAT | O_EXCL | O_RDONLY, 0644, NULL)) == -1){ perror(" mq_open(s1) error "); exit(EXIT_FAILURE); };;
	deskryptor_serwer = stworzKolejke(KOLEJKA_SERWER);

	char bufor_komunikatu[20];
	int a=0, b=0, wynik=0;
	char operator;
	char kolejka_klient[10];
	char wynik_dzialania[10];
	mqd_t deskryptor_klient;


	// serwer oczekuje na komunikaty ze swojej kolejki, wykonuje zadane dzialanie i odsyla wynik
	while(1){
		//if(mq_receive(deskryptor_serwer, bufor_komunikatu, 10000, NULL) == -1 ){ perror(" mq_receive(s1) error "); exit(EXIT_FAILURE); };
		odbierzKomunikat(deskryptor_serwer, bufor_komunikatu);

		sscanf(bufor_komunikatu, "%s %d%c%d", kolejka_klient, &a, &operator, &b);
		printf("\n kolejka: %s, a: %d, b: %d, operator: %c\n", kolejka_klient, a, b, operator);

		switch(operator){
			case '+':
				wynik = a + b;
				break;
			case '-':
				wynik = a - b;
				break;
			case '*':
				wynik = a * b;
				break;
			case '/':
				wynik = a / b;
				break;							
		};

		sprintf(wynik_dzialania, "%d", wynik);

		//if((deskryptor_klient = mq_open(kolejka_klient, O_WRONLY)) == -1){ perror(" mq_open(s2) error "); exit(EXIT_FAILURE); };
		//if(mq_send(deskryptor_klient, wynik_dzialania, sizeof(wynik_dzialania), 1) == -1 ){ perror(" mq_send(s1) error "); exit(EXIT_FAILURE); };
		//if(mq_close(deskryptor_klient) == -1 ){ perror(" mq_close(s1) error "); exit(EXIT_FAILURE); };

		deskryptor_klient = otworzKolejke(kolejka_klient, O_WRONLY);
		wyslijKomunikat(deskryptor_klient, wynik_dzialania, sizeof(wynik_dzialania));
		zamknijKolejke(deskryptor_klient);

	}

	// zamkniecie kolejki serwera (powinno byc w atexit)
	//mq_close(deskryptor_serwer);
	zamknijKolejke(deskryptor_serwer);


	return 0;
}
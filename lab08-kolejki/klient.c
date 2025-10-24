// Grzegorz Wojcik 26.05.2022
// Program realizujacy zadanie klienta. Pobiera dane, wysyla je do serwera i odbiera wynik.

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

	char kolejka_klient2[10];
	sprintf(kolejka_klient2, "%c%d", '/', getpid());

	printf("\n koniec programu --> kolejka: %s unlink()\n", kolejka_klient2);	// kolejka_klient2 = kolejka_klient
	usunKolejke(kolejka_klient2);
}

void signalHandler(){
	exit(EXIT_FAILURE);
}

int main(){

	// atexit
	if (atexit(koniec) != 0){
		perror(" atexit(k) error ");
		exit(EXIT_FAILURE);
	}

	// obsluga sygnalu SIGINT
	if (signal(SIGINT, signalHandler)==SIG_ERR) {
		perror(" SIGINT(k) error ");
	}

	// tworzy nazwe kolejki klienta
	int pid = getpid();
	char kolejka_klient[10];
	sprintf(kolejka_klient, "%s%d", "/", pid);

	// tworzy kolejke komunikatow klienta
	mqd_t deskryptor_klient;
	deskryptor_klient = stworzKolejke(kolejka_klient);

	// otwiera kolejke komunikatow serwera
	mqd_t deskryptor_serwer;
	deskryptor_serwer = otworzKolejke(KOLEJKA_SERWER, O_WRONLY);

	char dzialanie[10];
	char komunikat[20];
	char wynik[10];

	// pobiera dane z STDIN, wysyla do serwera dzialanie i odczytuje wynik
	while(scanf("%s", dzialanie) != EOF){
		sprintf(komunikat, "%s %s", kolejka_klient, dzialanie);
		printf(" Komunikat : %s\n", komunikat);

		wyslijKomunikat(deskryptor_serwer, komunikat, sizeof(komunikat));

		odbierzKomunikat(deskryptor_klient, wynik);
		printf(" Wynik: %s\n\n", wynik);

	}

	// zamkniecie kolejek (powinno byc w atexit)
	zamknijKolejke(deskryptor_klient);
	zamknijKolejke(deskryptor_serwer);

	return 0;
}
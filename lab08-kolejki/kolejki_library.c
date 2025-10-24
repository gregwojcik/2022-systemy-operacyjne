#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
// biblioteki obslugi kolejek komunikatow
#include <fcntl.h>
#include <mqueue.h>

mqd_t stworzKolejke(char *kolejka){
	mqd_t deskryptor;
	if((deskryptor = mq_open(kolejka, O_CREAT | O_EXCL | O_RDONLY, 0644, NULL)) == -1){ perror(" stworzKolejke error "); exit(EXIT_FAILURE); };
	return deskryptor;
}

mqd_t otworzKolejke(char *kolejka, int oflag){
	mqd_t deskryptor;
	if((deskryptor = mq_open(kolejka, oflag)) == -1){ perror(" otworzKolejke error "); exit(EXIT_FAILURE); };
	return deskryptor;
}

void wyslijKomunikat(mqd_t deskryptor, const char *komunikat, int dlugosc){
	if(mq_send(deskryptor, komunikat, dlugosc, 1) == -1 ){ perror(" wyslijKomunikat error "); exit(EXIT_FAILURE); };
}

void odbierzKomunikat(mqd_t deskryptor, char *komunikat){

	if(mq_receive(deskryptor, komunikat, 10000, NULL) == -1 ){ perror(" odbierzKomunikat error "); exit(EXIT_FAILURE); };	
}

void zamknijKolejke(mqd_t deskryptor){
	if(mq_close(deskryptor) == -1 ){ perror(" zamknijKolejke error "); exit(EXIT_FAILURE); };
}

void usunKolejke(char *nazwa){
	if(mq_unlink(nazwa) == -1 ){ perror(" usunKolejke error "); exit(EXIT_FAILURE); };
}


#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <unistd.h>
#include <semaphore.h>
#include <sys/stat.h>
#include <fcntl.h>

sem_t *semCreate(char *name, int value ){
	sem_t *sem;
	sem = sem_open(name, O_CREAT | O_EXCL, 0644, value );
	if(sem == SEM_FAILED){ perror(" semCreate error "); exit(1); }
	return sem;
}

sem_t *semOpen(char* name){
	sem_t *sem;
	sem = sem_open(name, O_CREAT);
	if(sem == SEM_FAILED){ perror(" semCreate error "); exit(1); }	
	return sem;
}

void semClose(sem_t *sem){
	if(sem_close(sem) == -1){ perror(" semClose error "); exit(1); };
}

void semDelete(char *name){
	if(sem_unlink(name) == -1){ perror(" semDelete error "); exit(1); };
}

void semPodnies(sem_t *sem){
	if(sem_post(sem) == -1 ){ perror(" semPodnies error "); exit(1); };
}

void semOpusc(sem_t *sem){
	if(sem_wait(sem) == -1 ){ perror(" semOpusc error "); exit(1); };
}

int semGetValue(sem_t *sem){

	int sval;
	if(sem_getvalue(sem, &sval) == -1 ){ perror(" semGetValue error "); exit(1); };

	return sval;
}

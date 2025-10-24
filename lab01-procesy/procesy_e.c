/* procesy_e
	program ustawiajacy dla kazdego PGID wartosc PID danego procesu*/

#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>

void wypiszProcesy(){
	printf("\n(UID)  : %d  (GID)  : %d  (PID)  : %d  (PPID) : %d  (PGID) : %d\n", getuid(), getgid(), getpid(), getppid(), getpgrp());
}

int main(){

	int i;

	printf("\nProces macierzysty :");
	wypiszProcesy();
	printf("\n--------------------------------------------------------------------------\n");

	for(i=1; i<=3; i++){

		switch (fork()){

			case -1:
				perror("fork error");
				exit(1);
				break;

			case 0:
				if(setpgid(getpid(), 0)==-1){
					perror("setpgid error");
					exit(1);
				}
				printf("\nProces potomny %d rzedu : ", i);
				wypiszProcesy();
				break;

			default:
				if(wait(0)==-1){
					perror("wait error");
					exit(1);
				}
				break;
		};
	}

  return 0;
}

/*The setpgid(pid_t pid, pid_t pgid) function shall either join an existing process group or create a new process group within the session of the calling process. The process group ID of a session leader shall not change. Upon successful completion, the process group ID of the process with a process ID that matches pid shall be set to pgid. As a special case, if pid is 0, the process ID of the calling process shall be used. Also, if pgid is 0, the process ID of the indicated process shall be used*/

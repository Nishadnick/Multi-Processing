/*
Name: Nishad S. Taksande
	Assignment: A05 - WAP to make zombie process become orphan, print status of each state
Requirement: 	Create a child process and print status that process is running
After some time print status that process is zombie state
After some time print zombie process cleared by init.
To print status use help of /proc//status file.
For eg: if child pid is 1234, open file /proc/1234/status and print first 3 lines
      5. If that file is not available means that process is cleared.

Sample execution:

1. ./zomb_orph
A child created with pid 1234
Name:  ./zomb_orph
State: S (sleeping)
Name:  /zomb_orph   (After some time)
State: Z (zombie)
Process 1234 cleared by init  (After some time)
	*/


#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>

int main()
{
		pid_t pid,pid2;
		char path[30];
		// Create a child process using fork()
		pid = fork();		
		if(pid > 0) // parent, pid -> child pid
		{
			pid2 = fork();
			if(pid2 > 0) // parent, pid -> child pid
			{
				printf("Status of Child Process %d\n",pid);
				//sprintf(path,"/proc/%d/status | head -3",pid);
				sprintf(path,"cat /proc/%d/status | head -3",pid);			
				printf("\nthis string %s \n",path);				
				//execlp("cat","cat",path,(char *) NULL);
				//execlp("cat",path,(char *) NULL);
				system(path);			//CHILD SLEEPING				
				sleep(5);
				system(path);			//CHILD BECAME ZHOMBIE!
				//printf("I am Parent with PID = %d\n", getpid()); // Executed by parent
				//printf("Parent died\n");
				sleep(5);						//the main program needs to be active to print last status
			}
			else if(pid2== 0)
			{
				sleep(10);
				printf("I am Child with PID = %d\n", getpid()); // Executed by child
				//system(path);					//increase sleep and chk status, the child1 was orphan but we could'nt see that
				printf("Child with pid %d Killed by init process\n",pid);
			}
			else // fork returned -1 (failed)
			{
				perror("fork");
				exit(1);
			}
		}
		//child, fork returns 0
		else if(pid == 0)
		{
				printf("I am Child with PID = %d\n", getpid()); // Executed by child
				sleep(5);
				//printf("Child died\n");
		}
		else // fork returned -1 (failed)
		{
				perror("fork");
				exit(1);
		}

		return 0;
}

//Type ps aux | grep 'z'  in another terminal after the child dies---> to see the zombie process
/*
Name: Nishad S Taksande
Title : A12 - Implement communication between two different processes using SHM

Pre-requisites:- 

Knowledge about system calls, How to read and understand ‘man pages’.
Good knowledge about Shared memory 
Objective: 
To understand how to establish communication between 2 different process.
Requirements: 

Create 2 different process by executing 2 different a.out (executable) file’s
Create SHM from any of the process. Either Process 1 or Process 2
In process 1 
Prompt the user to enter a string 
Convert the string into Upper case
Write the Upper case string  in shared memory
4.In process 2

Read the data from the shared memory 
Reverse input which is read from SHM
Write the Reverse string  in shared memory
5.Read the data from shared memory in process 1
6.Print the output string on stdout
Sample output :

Run the two process executable in two different tabs 

1. ./Process1 

Enter the string: Hello

Writing to shared memory ......

Reading from shared memory:  OLLEH

2. ./Process 2

Reading from shared memory :olleh

Writing to Shared memory ...
*/


/*------------------------------------------------------------------------------ 
 *
 *   Author         : Emertxe (http://www.emertxe.com) 
 *   Date           : Tue 01 Mar 2016 16:18:10 IST
 *   File           : t015.c
 *   Title          : IPC mechanism - Usage of Shared memory - Writer
 *   Description    : IPC mechanisms provide various ways and means to share 
 *                    information between multiple processes. Shared memory 
 *                    offers best performance in terms of speed as it avoids 
 *                    copying data un-necessarily. Here is an example of shared 
 *                    memory (writer) program that writes the data. 
 *
 *----------------------------------------------------------------------------*/
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <ctype.h>	
/* Define the shared memory size */
#define SMSIZE 100

int main()
{
		int shmid,num;
		char str[10];
		char *shm;
		key_t key;

		/* Key can be hardcoded, but use the same in reader & writer */
		key = 'B';


		/* Create a shared memory */
		shmid = shmget(key,SMSIZE,IPC_CREAT | 0664);

		if (shmid < 0)
		{
				perror("shmget");
				exit(1);
		}
		else
		{
				printf("Created shm with ID = %d\n", shmid);
				shm = shmat(shmid,NULL,0); //Attach to shared memory. Returns the address of shm
				//printf("Enter the number\n");
				//scanf("%d",&num);
				printf("Enter a small string\n");
				//getch();
				scanf(" %s",str);
				/* This is the reason why shared memory is the fastest form of IPC. You are manipulating
				   the shared memory as if it is a local pointer. This avoids un-necessary copy with Kernel */
				//*shm = *str;

			 char temp;
			for(int i=0; i<((strlen(str))/2); i++)
			{
				temp=str[i];
				str[i]=str[strlen(str)-1-i];
				str[strlen(str)-1-i]=temp;
			}
				strcpy(shm,str);				//better to copy separatly and completely
			sleep(15);
			printf("this is received :%s\n",shm);
				//Detach from shm
				shmdt(shm);
		}
}

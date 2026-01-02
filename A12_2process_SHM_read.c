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
 *   Title          : IPC mechanism - Usage of Shared memory - Reader 
 *   Description    : IPC mechanisms provide various ways and means to share 
 *                    information between multiple processes. Shared memory 
 *                    offers best performance in terms of speed as it avoids 
 *                    copying data un-necessarily. Here is an example of shared 
 *                    memory (reader) program that reads data. 
 *
 *----------------------------------------------------------------------------*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <ctype.h>			//toupper is in this thing!!
#define SMSIZE 100

int main()
{
	int i=0;
		char newstr[10];
    int shmid;
    key_t key;
    char *shm;

    /* Use the same key as in writer */
 	key = 'B';

    /* Get the shared memory, creation is already done */
	shmid = shmget(key,SMSIZE, 0664);
	printf("Got shm with ID = %d\n", shmid);

    if (shmid < 0)
    {
    	perror("shmget");
    	exit(1);
    }

	/* Attach to shared memory */
    shm = shmat(shmid,NULL,0);
    if (shm < 0)
    {
    	perror("shmat");
    	exit(0);
    }
    else
    {	
		printf("Value got from shared memory: %s\n",shm);
		while(shm[i]!='\0')
		{
			//printf("Value from shared memory:%c\n ",newstr[i]);
			newstr[i]=toupper(shm[i]);
			i++;
		}
		newstr[i]='\0';
		/* Read the value from shared memory and print */
		printf("we changed it to: %s  and sent\n",newstr);
	}
	
	/*
	 * TODO: 1. Detach & remove the shared memory. Confirm deletion by executing ipcs
	 *       2. Extend this program for assignment in order to exhange string
	 */

	strcpy(shm,newstr);
    // Detach from shm
    shmdt(shm);

    //Remove shared memory
 //   shmctl(shmid, IPC_RMID, 0);
 	  struct shmid_ds shm_ds; 
      shmctl(shmid, IPC_STAT, &shm_ds);
	  printf("Shared memory info :\n");
	  printf("Id of Shared memory is %d\n",shmid);
	  printf("Creator process pid is %d\n",shm_ds.shm_cpid);


		







 

}

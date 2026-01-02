/*
name: Nishad S. Taksande
Date: 17-jul-22
Assignment Title: A08 - WAP to create three child from the same parent
Description:
Create three child process from same parent. 
Parent has to wait for all three child process.
Print exit status of each child when they terminates.

Sample I/p :

Sample O/p : 
./three_child 

Child 1 with pid 2020 created 
Child 2 with pid 2021 created
Child 3 with pid 2022 created 
Child 2020 is terminated with code 0 
Child 2021 is terminated with code 0 
Child 2022 is terminated with code 0
*/

#include <stdio.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <stdlib.h>

int main()
{
    int pid1,pid2,pid3,dup1,dup2,dup3;	

	int status;
	printf("This is the PARENT with PID=%d \n ",getpid());
	pid1=fork();				//make a child	
	wait(NULL);									//parent wait for 1st child
	if((pid1)!=0)								//PARENT with 1st child
	{
		printf("This is the 1st CHILD with PID=%d \n ",pid1);
		pid2=fork();
		wait(NULL);									//parent (child1) wait for 2nd child
		if((pid2)!=0)								//PARENT with 2nd child
		{
			printf("This is the 2nd  CHILD with PID=%d \n ",pid2);
			pid3=fork();
			wait(NULL);									//parent (child2) wait for 3rd child
			if((pid3)!=0)								//PARENT with 3rd child
			{
				//printf("This is the 1st CHILD with PID=%d \n ",pid1);
				//printf("This is the 2nd CHILD with PID=%d \n ",pid2);
				printf("This is the 3nd CHILD with PID=%d \n ",pid3);
				
				if (WIFEXITED(status))
				{
					printf("The exit status of PID3 %d is %d\n",pid3,(WEXITSTATUS(status)));
				}
			//}
				if (WIFEXITED(status))
				{
					printf("The exit status of PID2 %d is %d\n",pid2,(WEXITSTATUS(status)));
				}			
		//}
				if (WIFEXITED(status))
				{
					printf("The exit status of PID1 %d is %d\n",pid1,(WEXITSTATUS(status)));
				}
			}
		}
	}
	
	
	return 0;
}
			
			
			

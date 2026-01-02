/*
name: Nishad S. Taksande
Date: 17-jul-22
Assignment Title: A08 - WAP to create three child from the same parent
Requirement: 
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
    int pid1,pid2,pid3,stp1,stp2,stp3;	
/*	if(count<3)
	{
		fork();
		count++;
	}
	else
	{
		return 0;
	}
*/
	int status;
	pid1=fork();				//make a child
	if((pid1)==0)								//this is a CHILD cz value is zero 
	{		
		printf("This is Child Process 1 with the PID = %d |PID of Parent= %d\n", getpid(), getppid());					
	}
	else if((pid1)!=0)							//this is a PARENT cz value is non-zero child pid
	{	
		pid2=fork();
		if((pid2)==0)								//this is a CHILD cz value is zero 
		{			
			printf("This is Child Process 2 with the PID = %d |PID of Parent= %d\n", getpid(), getppid());						
		}
		else if((pid2)!=0)							//this is a PARENT cz value is non-zero child pid
		{	
			pid3=fork();
			if((pid3)==0)								//this is a CHILD cz value is zero 
			{				
				printf("This is Child Process 3 with the PID = %d |PID of Parent= %d\n", getpid(), getppid());						
			}			
			else if((pid3)!=0)							//this is a PARENT cz value is non-zero child pid
			{				
				printf("This is a Parent Process with the PID = %d\n",  getpid());
				
				stp1=wait(pid1);
				//waitpid(pid1, &status, 0);
				
				//if(WIFEXITED(pid1))
				{
					printf("This is child1 %d end with exit code %d and exit status %d\n",dup1,WIFEXITED(pid1),WEXITSTATUS(pid1));
				}	
			}
			stp2=wait(pid2);
			//waitpid(pid2, &status, 0);
			
			//if(WIFEXITED(pid2))
			{
				printf("This is child2 %d end with exit code %d and exit status %d\n",dup2,WIFEXITED(pid2),WEXITSTATUS(pid2));
			}
		}
		stp3=wait(pid3);
		//waitpid(pid3, &status, 0);
		
		//if(WIFEXITED(pid3))
		{
		//	printf("This is child  %d end with exit code %d and exit status %d\n",pid1,WIFEXITED(status),WEXITSTATUS(status));
		//	printf("This is child  %d end with exit code %d and exit status %d\n",pid2,WIFEXITED(status),WEXITSTATUS(status));
			printf("This is child3 %d end with exit code %d and exit status %d\n",dup3,WIFEXITED(pid3),WEXITSTATUS(pid3));
		}
		
	}
	
	return 0;
}
			
			
			
			
			
			
			
			
			
			
			
			
			
			
			
/*			
			else if((pid3=getpid())!=0)							//this is a PARENT cz value is non-zero child pid
			{	
				printf("This is a Parent Process ");
				printf("with the PID = %d\n",  getpid());
				//printf("This is the PID of Parent = %d\n", getppid());		//no need i guess
				//printf("This is a child 1 end %d \n",wait(NULL));				//this is the order of END 1,2,3
				//wait(NULL);
				printf("This is child 1 end with wait(PID1) %d\n",wait(NULL));
				//waitpid(pid1, &status, 0);
				//printf("This is child 1 end with exit code %d and exit status %d\n",WIFEXITED(status),WEXITSTATUS(status));	
			}
			//printf("This is a child 2 end %d \n",wait(NULL));
			//wait(NULL);
			printf("This is child 2 end with wait(PID2) %d\n",wait(NULL));
			//waitpid(pid2, &status, 0);
			//printf("This is child 2 end with exit code %d and exit status %d\n",WIFEXITED(status),WEXITSTATUS(status));	
		}			
		//printf("This is a child 3 end %d \n",wait(NULL));
		//wait(NULL);
		printf("This is child 3 end with wait(PID3) %d\n",wait(NULL));
		//waitpid(pid3, &status, 0);
		//printf("This is child 3 end with exit code %d and exit status %d\n",WIFEXITED(status),WEXITSTATUS(status));	
	}
	
    return 0;
}
*/

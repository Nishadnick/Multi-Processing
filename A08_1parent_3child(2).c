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
//#include <sys/types.h> 
#include <unistd.h>
#include <stdlib.h>

int main()
{
    int pid1,pid2,pid3;
	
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
					//make a child
	if((pid1=getpid())==0)								//this is a CHILD cz value is zero 
	{
		printf("This is a Child Process 1\n");
		printf("This is the PID = %d\n", pid1);
		printf("This is the PID of Parent = %d\n", getppid);		
	}
	else if((pid1=getpid())!=0)							//this is a PARENT cz value is non-zero child pid
	{	
		fork();
		if((pid2=getpid())==0)								//this is a CHILD cz value is zero 
		{
			printf("This is a Child Process 2\n");
			printf("This is the PID = %d\n", pid2);
			printf("This is the PID of Parent = %d\n", getppid);		
		}
		else if((pid2=getpid())!=0)							//this is a PARENT cz value is non-zero child pid
		{	
			fork();
			if((pid3=getpid())==0)								//this is a CHILD cz value is zero 
			{
				printf("This is a Child Process 3\n");
				printf("This is the PID = %d\n", pid3);
				printf("This is the PID of Parent = %d\n", getppid);		
			}
			else if((pid3=getpid())!=0)							//this is a PARENT cz value is non-zero child pid
			{	
				printf("This is a Parent Process\n");
				printf("This is the PID of child3= %d\n", pid3);
				printf("This is the PID of Parent = %d\n", getppid);
			}
			printf("This is a Parent Process\n");
			printf("This is the PID of child2= %d\n", pid2);
			printf("This is the PID of Parent = %d\n", getppid);
		}			
		printf("This is a Parent Process\n");
		printf("This is the PID of child1= %d\n", pid1);
		printf("This is the PID of Parent = %d\n", getppid);
	}
    return 0;
}


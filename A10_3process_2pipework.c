/*
Name: Nishad S. Taksande
Assignment: A09 - Implement communication between two related processes using one pipe
Requirements:
Create two child process and execute commands passed from command-line arguments 
Each command is separated by a '|' (pipe) character. 
First child execute first command (with or without options) and pass o/p to next. 
Second child executes second command (after '|') will reads I/p from first cmd. 
Parent will wait for both child process to finish .
Sample execution: 

./pipe (No arguments)
    Error: No arguments passed Usage: ./pipe   <command1 > '|'   <command2>   

2. ./pipe ls  

    Error: Insufficient arguments passed Usage: ./pipe  <command1 > '|'   <command2>   

3. ./pipe ls '|' wc

    5 25 4. 

4. ./pipe ls ­ -l -­a '|' wc -­l ­-w 

    10 15
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>

// Driver code

int main(int argc, char* argv[])	
{
	
	int i=1, pipes=0, pipefd1[2],pipefd2[2],pid1,pid2,pid3,index1=0,index2=0,index3=0,status;
	
	char *cmd1[70];
	char *cmd2[70];
	char *cmd3[70];
	//int no_of_args=argc;
	//printf("argc %d\n",argc);
	if(argc < 6)			//file
	{		
		printf("Error: inSufficient arguments passed.\n Usage: ./pipe   <command1 > '|'   <command2> '|'   <command3>\n");  
		exit(-1);
	}
	
	while(i < (argc))
	{
		if((strcmp(argv[0],"|") !=0) && (strcmp(argv[argc-1],"|") !=0))		//checking for 1st and last condition
		{
			if(strcmp(argv[i],"|")!=0)							//chk for commands and flags
			{
				if(pipes==0)
				{
					//strcpy(cmd1[index1++],argv[i]);				//making a listing of commands and its flags
					cmd1[index1++]=argv[i];
				}
				else if(pipes==1)
				{					
					//strcpy(cmd2[index2++],argv[i]);
					cmd2[index2++]=argv[i];				
				}
				else if(pipes==2)
				{
					//strcpy(cmd3[index3++],argv[i]);
					cmd3[index3++]=argv[i];
				}
			}
			else if(strcmp(argv[i],"|")==0)						//chk if pipe found
			{
				pipes++;										//increase pipe				
			}						
		}
		else													//end condition fault
		{
			printf("ERROR: START or END cannot be | \n");
			exit(-1);
		}
		//in this part there's an extra weird iteration where i=0 and pipes =0 again?!!?
		//so that might be becasue of the child running main() again in parent 
		i++;	
	}
	cmd1[index1]='\0';		
	cmd2[index2]='\0';
	cmd3[index3]='\0';
	
	//printf("pipes %d and argc %d\n",pipes,argc);
	if(pipes!=2)
	{												//but cannot be >2
		printf("ERROR: INVAILD no. of PIPES\n");
		exit(-1);
	}
	//printf("the pipes %d\n",pipes);
	//starting the piping process
	if(pipe(pipefd1)==-1)					//MAKING the 1st PIPE
	{
		printf("ERROR: PIPE1 FAIL\n");
		exit(-1);
	}
	if((pid1=fork())==-1)					 //CREATING 1st child, this is were condition chk is already happening
	{
		printf("ERROR: FORK1 FAIL for CHILD1\n");
		exit(-1);
	}
	else if((pid1)==0)						//we can just ck by PID here as 1st CHILD<===================================
	{
		printf("child 1\n");			
		//close(pipefd2[0]);
		//close(pipefd2[1]);
		close(pipefd1[0]);
		if((dup2(pipefd1[1], 1))==-1)		//duplicate the pipefd1[1] (write of pipe1) fd to stdout 1 value
		{
			printf("ERROR: DUP2 WRITE FAIL for PIPE1 CHILD1\n");
			exit(-1);
		}	
	//	close(pipefd1[0]);
	//	close(pipefd1[1]);
	//	close(pipefd2[0]);
	//	close(pipefd2[1]);						//..trying to close everything
		
		if((execvp(cmd1[0], cmd1))==-1)
		{
			printf("ERROR: EXECVP FAIL for CHILD1\n");
			exit(-1);
		}
		
		return 0;
		//_exit(0);
		
	}
	else if((pid1)!=0)				//PARENT again	<=================================================================>
	{
		if(pipe(pipefd2)==-1)						//MAKING the 2nd PIPE
		{
			printf("ERROR: PIPE2 FAIL for PIPE2\n");
			exit(-1);
		}
		if((pid2=fork())==-1)					 //CREATING 2nd child, this is were condition chk is already happening
		{
			printf("ERROR: FORK2 FAIL for CHILD2\n");
			exit(-1);
		}
		else if((pid2)==0)						//we can just ck by PID here as 2nd CHILD<===================================
		{	
			sleep(0.5);
			printf("Child 2\n");
			//close(pipefd2[0]);
			//close(pipefd2[1]);
			close(pipefd1[1]);
			if((dup2(pipefd1[0], 0))==-1)		//duplicate the pipefd1[0] (read of pipe1) fd to stdout 0 value
			{
				printf("ERROR: DUP2 READ FAIL for PIPE1 CHILD2\n");
				exit(-1);
			}	
			//close(pipefd1[0]);
			//close(pipefd1[1]);
			close(pipefd2[0]);
			if((dup2(pipefd2[1], 1))==-1)		//duplicate the pipefd2[0] (write of pipe2) fd to stdin 1 value
			{
				printf("ERROR: DUP2 WRITE FAIL for PIPE2 CHILD2\n");
				exit(-1);
			}		
		//	close(pipefd1[0]);
		//	close(pipefd1[1]);
		//	close(pipefd2[0]);
		//	close(pipefd2[1]);			
			if((execvp(cmd2[0], cmd2))==-1)
			{
				printf("ERROR: EXECVP FAIL for CHILD2\n");
				exit(-1);
			}
			printf("1st pipe execute\n");	
			return 0;
			
		}
		else if((pid2)!=0)				//PARENT AGAIN	<=================================================================>			
		{		
			if((pid3=fork())==-1)					 //CREATING 3nd child, this is were condition chk is already happening
			{
				printf("ERROR: FORK2 FAIL for CHILD3\n");
				exit(-1);
			}
			else if((pid3)==0)						//we can just ck by PID here as 3nd CHILD<===================================
			{	sleep(0.75);
				printf("Child 3\n");
			 	//close(pipefd1[0]);
			 	close(pipefd1[1]);
				close(pipefd2[1]);
				if((dup2(pipefd2[0], 0))==-1)		//duplicate the pipefd2[0] (read of pipe2) fd to stdout 0 value
				{
					printf("ERROR: DUP2 READ FAIL for PIPE2 CHILD3\n");
					exit(-1);
				}							
			//	close(pipefd1[0]);
			//	close(pipefd1[1]);
			//	close(pipefd2[0]);
			//	close(pipefd2[1]);
				if((execvp(cmd3[0], cmd3))==-1)
				{
					printf("ERROR: EXECVP FAIL for CHILD3\n");
					exit(-1);
				}
				printf("again 2nd pipe execute\n");		
				return 0;
				
			}
			//wait(NULL);			
		}	
		//wait(NULL);
	}  
	//wait(NULL);
	//wait(NULL);
	//wait(NULL);
	
	close(pipefd1[0]);
	close(pipefd1[1]);
	close(pipefd2[0]);
	close(pipefd2[1]);
	//printf("\n");
	//wait(NULL);
	for (i = 0; i < 3; i++)
   		wait(&status);
	return 0;
}


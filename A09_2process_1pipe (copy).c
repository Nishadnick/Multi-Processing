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
int main(int argc, char * argv[] )
{
	int i=1, pipes=0, pipefd1[2],pipefd2[2],pipefd3[2],pid1,pid2,pid3,index1=0,index2=0,index3=0;
	
	char *cmd1[50];
	char *cmd2[50];
	//char *cmd3[50];
	if(argc<4)			//file
	{		
		printf("Error: inSufficient arguments passed.\n Usage: ./pipe   <command1 > '|'   <command2> \n");  
		exit(-1);
	}
	//printf("%d\n",argc);
	//printf("%s\n",argv[argc-1]);
	
	while(i < (argc))			//
	{	//printf("LINE CHK\n");
		if((strcmp(argv[0],"|") !=0) && (strcmp(argv[argc-1],"|") !=0))		//checking for 1st and last condition
		{
			if(strcmp(argv[i],"|")!=0)							//chk for commands and flags
			{
				
				if(pipes==0)
				{					
					//printf("LINE CHK if\n");
					//strcpy(cmd1,argv[i]);				//making a listing of commands and its flags
					cmd1[index1++]=argv[i];
					//printf("comm %s\n",cmd1[index1]);					
				}
				else if(pipes==1)
				{
					//printf("LINE CHK else if\n");
					//printf("argv %s\n",argv[i]);
					//strcpy(cmd2[index2++],argv[i]);
					cmd2[index2++]=argv[i];
					//printf("comm %s\n",cmd2[index2]);		
				}
		//		else if(pipes==2)
				{
		//			strcpy(cmd3[index3++],argv[i]);
				}
			}
			else if(strcmp(argv[i],"|")==0)						//chk if pipe found
			{
				pipes++;										//increase pipe
				//printf("argc %d\n",i);
				//printf("argv %s\n",argv[i]);
				if(pipes>1)
				{												//but cannot be >2
					printf("ERROR: Too many Agruments\n");
					exit(-1);
				}
				printf("LINE CHK pipe\n");
			}		
		}
		else													//end condition fault
		{
			printf("ERROR: START or END cannot be | \n");
			exit(-1);
		}
		i++;
	}
	
	cmd1[index1]='\0';								//giving a NULL //== works!??
	cmd2[index2]='\0';
	
	//*cmd1[index3]=='\0';	
	//staring the piping process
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
	else if((pid1)==0)						//we can just ck by PID here as 1st child
	{
											//child runs command									
		close(pipefd1[0]);				//Close the read end for the 1st child
		if((dup2(pipefd1[1], 1))==-1)		//duplicate the pipefd1[1] (write) fd to stdout 1 value
		{
			printf("ERROR: DUP2 WRITE FAIL for PIPE1 CHILD1\n");
			exit(-1);
		}
		if((execvp(cmd1[0], cmd1))==-1)
		{
			printf("ERROR: EXECVP FAIL for CHILD1\n");
			exit(-1);
		}
	}
	else if((pid1)!=0)				//PARENT again	<=================================================================>
	{
		if((pid2=fork())==-1)					 //CREATING 2nd child, this is were condition chk is already happening
		{
			printf("ERROR: FORK2 FAIL for CHILD2\n");
			exit(-1);
		}
		else if((pid2)==0)						//we can just ck by PID here as 2nd child
		{
												//child runs comman	
			close(pipefd1[1]);					//Close the WRITE end of the 2nd PIPE
			if((dup2(pipefd1[0], 0))==-1)		//duplicate the pipefd2[0] (read) fd to stdout 0 value
			{
				printf("ERROR: DUP2 READ FAIL for PIPE1 CHILD1\n");
				exit(-1);
			}	
			//printf("CHILD 2\n");
			close(pipefd1[0]);					//close READ end of pipefd1
			if((execvp(cmd2[0], cmd2))==-1)
			{
				printf("ERROR: EXECVP FAIL for CHILD2\n");
				exit(-1);
			}			
			
		}	
	}
    
	return 0;
}










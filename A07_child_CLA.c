/*
Name: Nishad S. Taksande
Assignment :A07 - WAP to create child process to execute command passed through command line
Requirement: 	Create child and execute a command passed from command-line arguments.  
If no arguments passed print a usage message.
In case any wrong command passed, print an error message.
After child terminates print the exit status of child process.
Sample execution: -
1. No args passed (Print usage info)
./exe_child Usage: ./exe_child args...
2. Valid arg. passed
./exe_child date
This is the CHILD process, with id 11612
Wed Apr  4 13:27:19 IST 2012
Child exited with status 0
*/
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/types.h>
#include <sys/wait.h>
  

// Driver code
int main(int argc, char** argv)
{
	char comm[10];
	pid_t ret,new_pid,value;
	int i,status;
   	//char* arr[] = {"ls", "-l", "-a", "-i", NULL}

	if(argc<2)
	{
		printf("./exe_child Usage: ./exe_child args...");
		return 0;
	}
/*		for(i=0;i<argc;i++)
		{
			printf("	%s	\n",argv[i]);
		}
*/	
	//strcpy(comm,argv[0]);
	//argv++;
	ret = fork();	//ret=0
	
	if(ret==0)					//child, fork returns 0
	{
		//child process -> read		
		printf("This is a child  %d		%d\n",getpid(),ret);
		value=execvp(argv[1],argv+1);			//execvp(const char *file, char *const argv[]);	1st is file name or path, 2nd is ptr
										//without giving index we can access ptr
		if(value==-1)
		{
			perror(argv[1]);
			exit(1);
		}
	}
	else if (ret>0)				// parent, pid -> child pid
	{
		//Parent -> write on pipe
		printf("This is a Parent  %d\n",getpid());
		new_pid=waitpid(ret,&status,0);
		if(WIFEXITED(status)==1)
		{
			printf("The child  %d  %d	exited with %d status\n",new_pid,ret,WEXITSTATUS(status));
		}
	}
	else			// fork returned -1 (failed)
	{
		perror("fork");
		exit(1);
	}	
    return 0;
}
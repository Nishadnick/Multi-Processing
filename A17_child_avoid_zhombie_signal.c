/*
Name: Nishad S Taksande
Title : A17 - WAP to avoid child become zombie by using signal handlers

Pre-requisites:
• Knowledge about system calls, How to read and understand ‘man pages’. 
• Good knowledge about signals and signal handling. 
• Working of sigaction system call. 

Objective: To understand, how to avoid zombie asynchronously . 

Requirements: 
 Write two separate programs for both methods.
 Method 1 ﻿﻿

1. Create a child process. 
2. Write a signal handler function for SIGCHLD to avoid child become zombie (Do man 7 signal for SIGCHLD) . 
3. Write code inside handler to avoid zombie and print child exit status.﻿ 

  Method 2
 1. Create a child process. 
 2. Use sa_flag from struct sigaction to avoid zombie (Refer man ). 
 3. Prints the child exit status inside handler.

Sample execution:  
1. ./avoid_zombie 
child  terminated with exit code 0.
*/



#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <signal.h>

typedef void (*sighandler_t)(int);

//struct sigaction								//we make a object of this used def data type 
//{
//	void(*sa_handler)(int);						//this fucntion recieves signum (signal number) as arg
//	void(*sa_sigaction)(int, siginfo_t *, void *);
//	sigset_t sa_mask;
//	int sa_flags;
//	void (*sa_restorer)(void);
//}
int pid1;
void signal_handle(int signum, siginfo_t * action, void * data)
{
	printf("We are in Handler now");
	printf("A Child with PID %d has Definitly Died\n",pid1);	//the control came to handler as and when the child Died
	
	printf("thisis the exit status of child %d\n",action->si_status);
}
//sigaddset(sigset_t *set, int signum);

int main()
{
	printf("This is the main() ");
	printf("PID of Parent is %d\n",getpid());
		struct sigaction action;
		memset(&block,0,sizeof(action));	
		action.sa_flags=SA_NOCLDWAIT|SA_SIGINFO;		//this flag is set..so sa_sigaction will work instead of sa_handler
		action.sa_sigaction=&signal_handle;				//sigaction will act with SA_NOCLDWAIT flag so no zhombie
	
	if((pid1=fork())==-1)
	{
		printf("Error: Fork Fail\n");
		exit(-1);
	}
	else if(pid1==0)								//this is child
	{
		printf("This is the Child ");
		printf("with PID  %d\n",getpid());
		
	}
	else												//PARENT
	{	

//		action.sa_flags=SA_NOCLDWAIT|SA_SIGINFO;		
//		action.sa_sigaction=&signal_handle;					
		sigaction(SIGCHLD,&action,NULL);				//these are the 3 args for handler, 1st signum will be signal 
		sleep(3);										//if sleep is not given to parent then it might die before child
	//while(1);
	}
		return 0;
}







/*
Name: Nishad S Taksande
Title : A16 - WAP to block certain signals from being received from command line.

Pre-requisites:

• Knowledge about system calls, How to read and understand ‘man pages’. 
• Good knowledge about signals and signal handling.
 • Working of sigaction system call and signal masking. 
Objective: 

 To understand importance of signal masking. 
Requirements: 

1. Write a signal handler function for any signal, say SIGINT .
2. While its running inside handler (use loop) block other signals(atleast 3) being received . 
3. Use sa_mask from struct sigaction to set signals to be blocked (Refer man ). 
4. To create a signal set use variable of sigset_t. 
5. To add or remove signals from set use sigaddset, sigdelset functions (refer man). 
6. Process will receive blocked signals once its out from handler. ﻿

Sample execution: 

 1. ./block_signal
      Process 2345 waiting for signal.. press ctrl + c from terminal. 
      SIGINT received  
Inside handler 
Inside handler 
.....

2. Now open another terminal and send signal to process using kill command. 
Bash$ kill ­SIGUSR1 2345 
Bash$ kill ­SIGTERM 2345 
Bash$ kill ­SIGABRT 2345 

3. After exiting from handler will respond to blocked signal.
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

void signal_handle(int signum, siginfo_t * action, void * data)
{
	int i=0;
	printf("cntrl+c was pressed\n");				//after SIGINT is running, none of the other killer signals will work
	while(i++<10)
	{
		printf("This is the Handler\n");			//and if we press contrl+c again here, then this count doen will start again
		sleep(5);
	}
}
//sigaddset(sigset_t *set, int signum);
//to block a particular signal, we need to mask it using [sigset_t sa_mask;] variable
//so to register a signal to block we have to declare a variable with [sigset_t datatype]

int main()
{
	printf("This is the main() ");
	printf("PID of Process is %d\n",getpid());
	
	printf(" Waiting for SIGINT\n");
	struct sigaction action;
	sigset_t block;								// this will hold the blocked signals
	memset(&block,0,sizeof(action));			//initialising with 0
	
	action.sa_flags=SA_SIGINFO;					//this flag is set..so sa_sigaction will work instead of sa_handler
	action.sa_sigaction=&signal_handle;			//name of signal handler
	
	sigemptyset(&block);						//first empty all the signals from this block variable
	sigaddset(&block,SIGABRT);					//add signals to block 1by1, 
	sigaddset(&block,SIGUSR1);					//we could use number also inplace of these capital strings
	sigaddset(&block,SIGTERM);
	//ths statement should be here otherwise the signal blocking doesn't work
	action.sa_mask=block;						//copy the block variable into the sa_mask
	
	sigaction(SIGINT,&action,NULL);				//these are the 3 args for handler, action is the whole structure
	while(1);
	
		return 0;
}







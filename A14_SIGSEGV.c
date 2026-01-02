/*
Name: Nishad S Taksande
Title : A14 - WAP to print the address which is causing Segmentation fault

Pre-requisites:
Knowledge about system calls, How to read and understand ‘man pages’.
Good knowledge about signals and signal handling.
Working of sigaction system calls. 

Objective:  To understand working of signal handling. 

Requirements: 
Write a signal handler function to print address which caused seg-fault(SIGSEGV). 
Use sigaction system call to register signal. 
Use struct siginfo from sa_sigaction to print address (Read man page). 
Create a segmentation fault from code. 
When error occurs program should print address and exit. 

Sample execution: 
 ./sigsegv 
Segmentation fault ..!! 
Address 0x123456 caused error
*/

//struct sigaction								//we make a object of this used def data type 
//{
//	void(*sa_handler)(int);						//this fucntion recieves signum (signal number) as arg
//	void(*sa_sigaction)(int, siginfo_t *, void *);
//	sigset_t sa_mask;
//	int sa_flags;
//	void (*sa_restorer)(void);
//}
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <string.h>


void seg_handle(int signum, siginfo_t* signa , void * data)
{
	
	printf("Thisis the Segmentation fault Handeler\n");
	if(signum==SIGSEGV)
	{
		printf("this happened because of %p address\n",signa->si_addr);
		//signal(SIGSEGV,SIG_DFL);
	}
	exit(0);
	
}

int main()
{
	struct sigaction signa;
	memset(&signa,0,sizeof(signa));
	
	signa.sa_flags = SA_SIGINFO;
	signa.sa_sigaction = seg_handle;
	sigaction(SIGSEGV,&signa,NULL);
	int *ptr=(int *)10;
	//int *ptr=NULL;
	
	//printf("addre %ls\n",ptr);			//shoulc be value of address
	
	ptr=(int *)20;
	printf("addre %d\n",*ptr);
	//printf("This is it\n");
	return 0;
}


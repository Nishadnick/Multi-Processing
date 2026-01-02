/*
Name: Nishad S Taksande
Title : A15 - WAP to implement alarm with snooze for given time and date using SIGALRM

Pre-requisites:
Knowledge about system calls, How to read and understand ‘man pages’.
Good knowledge about signals and signal handling.
Working of sigaction  and alarm system calls. 

Objective:  To understand signal and time related system calls. 

Requirements: 
1. User gives the time and date from command-line arguments.
2. Validate the time eg: Do not go behind the current time.
3. Date is an option, if user not providing date consider it as today.
4. In handler, avoid all user communication(printf, scanf etc) and loops. Make it minimal as possible.
 5. After the alarm expires, display a ALARM message along with date and time.
6. Prompt the user whether he wants to stop or snooze.
7. If user selects stop, terminate the program.
8. If user selects snooze, prompt for snooze time in minutes. If user enters the time, reset the alarm to the entered time in minutes .If user doesn't enter time, default the snooze time to 1 mins

Sample execution: 

1. ./alarm (No arguments) 
Error: No arguments passed
Usage: ./alarm  [dd/mm/yy] 

2. ./alarm 30:15 
Error: Invalid time 

3. ./alarm 22:10 
set alarm for 10:10 PM for today 

4. ./alarm 22:10 02/03/16
set alarm for 10:10 PM for today 

5. When alarm occurs 
Wake­up...Alarm..!! 
1. Snooze     2. Exit 
if user select 
1 Enter snooze time :
2 
( After 2 mins above process will repeat until user gives exit)
*/


#define _XOPEN_SOURCE       /* See feature_test_macros(7) */
#include <time.h>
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

//struct tm 
//{
//   int tm_sec;    /* Seconds (0-60) */
//   int tm_min;    /* Minutes (0-59) */
//   int tm_hour;   /* Hours (0-23) */
//   int tm_mday;   /* Day of the month (1-31) */
//   int tm_mon;    /* Month (0-11) */
//   int tm_year;   /* Year - 1900 */
//   int tm_wday;   /* Day of the week (0-6, Sunday = 0) */
//   int tm_yday;   /* Day in the year (0-365, 1 Jan = 0) */
//   int tm_isdst;  /* Daylight saving time */
//  };


int flag;
void alrm_handler(int signum)
{
	if(signum==SIGALRM)
	{
		printf("this is what you wanted\n");
		flag=1;
	}
}


int main(int argc, char *argv[])
{
	
	time_t epoch_time,new_time;
	struct tm *timey;			//for universal time
	struct tm cla_time;			//for new time
	char buff[50];
	
	if(argc<2)
	{
		printf("error:Time not provided\n");
		exit(-1);
	}
	else if(argc>2)
	{
		printf("error:Invalid no. of arguments\n");
		exit(-1);
	}	
		
		
	memset(&timey,0,sizeof(struct tm));
	memset(&cla_time,0,sizeof(struct tm));
	
	
	epoch_time=time(NULL);								//this is the calender time (only numbers in %ld)
	printf("the epoch_time is %ld\n",epoch_time);		//we can easily get this current time
	
	
	strptime(argv[1],"%H:%M:%S",&cla_time);				//we read the values in this format! means the 'cla_time' structure
	strftime(buff,sizeof(buff),"%H%M%S",&cla_time);		//has items which will store these values in proper	datatype variables
	
	//printf("the time is %s\n",buff);					//chk them here
	//printf("mins %d\n", timey->tm_min);
	
	printf("mins %d\n", cla_time.tm_hour);				//these are the 3 structure variables that we have 
	printf("mins %d\n", cla_time.tm_min);				//hours, mins, secs
	printf("mins %d\n", cla_time.tm_sec);				//as we still don't have the remaining structure items
	printf("the new_time   is %ld\n",mktime(&cla_time));//this value will be wrong
	
	time(&new_time);									//now just use an arbitrary var which will get the epochtime
	timey=localtime(&new_time);							//now we put these values & connect to 'timey' structure pointer
	
										//only done so we can copy some structure variables from 'timey' to 'cla_time'
	//HR:MIN:SEC						//we already have these values
	{									//Remaining values are copied from 'timey' structure pointer into 'cla_time' structure
		cla_time.tm_mday = timey->tm_mday;				/* Day of the month (1-31) */
		cla_time.tm_mon  = timey->tm_mon;				/* Month (0-11) */
		cla_time.tm_year = timey->tm_year;				/* Year - 1900 */
		cla_time.tm_wday = timey->tm_wday;   			/* Day of the week (0-6, Sunday = 0) */
   		cla_time.tm_yday = timey->tm_yday;   			/* Day in the year (0-365, 1 Jan = 0) */
    	cla_time.tm_isdst = timey->tm_isdst;  			/* Daylight saving time */
	}
	printf("the Cla new_time   is %ld\n",mktime(&cla_time));	//cla_time as all structure elements populated 
																//so it generated a proper valid value now
	printf("the Epoch timey new_time   is %ld\n",mktime(timey));		//this just has the epoch time
	
	//now we start the program
	int seconds=0,choise,snoz_time;
	seconds=(mktime(&cla_time))-(mktime(timey));
	printf("seconds remaining =%d\n",seconds);
	
	if(seconds<0)
	{
		printf("error:Invalid Time provided\n");
		exit(-1);
	}
	
	signal(SIGALRM,alrm_handler);
	
	alarm(seconds);
	while(1)
	{
	if(flag==1)
	{
		printf("ALARM TIME!!!ALARM TIME!!!ALARM TIME!!!\n");
		printf("DO you want ta Snooze it or not?! \n");
		printf("press 1. for YES!!! || 2. for NO!!!\n");
		scanf("%d",&choise);
		
		if(choise==1)
		{
			printf("Snooze for how long??\n");
			scanf("%d",&snoz_time);
			printf("ok...\n");
			flag=0;
			alarm(snoz_time);					//additional alarm
			
		}
		else if(choise==2)
		{exit(1);}
	}
	}
	//Alarm clock   from where is this strng coming at the end!!
//	time(&new_time);
//	timey=localtime(&new_time);
//	{
//		  timey->tm_sec=cla_time.tm_sec ;  	/* Seconds (0-60) */
//		  timey->tm_min=cla_time.tm_min ; 		/* Minutes (0-59) */
//		  timey->tm_hour=cla_time.tm_hour ; 	/* Hours (0-23) */
//		  timey->tm_mday=cla_time.tm_mday ;		/* Day of the month (1-31) */
//		  timey->tm_mon=cla_time.tm_mon ;		/* Month (0-11) */
//		  timey->tm_year=cla_time.tm_year ;		/* Year - 1900 */
//	}
	
	
	//printf("the timey new_time   is %ld\n",new_time);
	//timey=time(&cla_time);
	//time(&cla_time);
	//timey=localtime(&cla_time);
	
	//time(&new_time);
	//timey=localtime(&new_time);
	//printf("the new_time   is %ld\n",mktime(timey));
	{
//		 cla_time.tm_sec  = timey->tm_sec;  	/* Seconds (0-60) */
//		 cla_time.tm_min  = timey->tm_min; 		/* Minutes (0-59) */
//		 cla_time.tm_hour = timey->tm_hour; 	/* Hours (0-23) */
//		 cla_time.tm_mday = timey->tm_mday;		/* Day of the month (1-31) */
//		 cla_time.tm_mon  = timey->tm_mon;		/* Month (0-11) */
//		 cla_time.tm_year = timey->tm_year;		/* Year - 1900 */
	}

	
	
	//printf("the new_time   is %ld\n",mktime(&cla_time));
	//printf("the new_time   is %ld\n",mktime(timey));		//this just gives epoch time so no
	
	//time(&cla_time);
	//timey=localtime(&cla_time);
	//new_time=
	//	mktime(&timey);
	//strptime(argv[1],"%H:%M:%S",&cla_time);
	//printf("the new_time   is %ld\n",mktime(&cla_time));
	
	
	//time(&the_time);
	//timey=localtime(&the_time);
	
	//timey=time(&the_time);
	//printf("mktimey time is %ld\n",mktime(timey));
	
	//printf("time is %s\n",mktime(timey));
	//printf("time is %s\n",asctime(timey));
	//printf("time is %d %d %d\n",timey->tm_hour,timey->tm_min,timey->tm_sec);
	
	//struct sigaction action;
//	signal(SIGALRM,signal_handle);
															//given time - local time = alarm time
//	alarm(5);
//	int i=0;
//	while(1)
	
//		printf("in the main\n");
//		sleep(1);
	
//	while(1);
	
	return 0;
}

/*
 time_t rawtime;
  struct tm * timeinfo;

  time ( &rawtime );					//why double times?
  timeinfo = localtime ( &rawtime );
  printf ( "Current local time and date: %s", asctime (timeinfo) );	//what is this ()
*/





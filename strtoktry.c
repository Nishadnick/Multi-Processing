#include <stdio.h>

#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <signal.h>
  
// Impliment strtok
int main(int argc, char *argv[])
{
	int j;
	/*
	char *comm;
	comm=strtok(*argv,"|");
   	while(comm!=NULL)
	{
		printf("%s\n",comm);
		comm=strtok(NULL,"|");
	}
	printf("FINNISHED\n");
	*/
	for(j=0;argv+j!=NULL;j++)
	{
		printf(" %s \n",*(argv+j));
	}
    return 0;
}
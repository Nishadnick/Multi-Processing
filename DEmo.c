#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <signal.h>
  
// Driver code
int main()
{
   							//	ls | wc
	int p[2];
	pid_t ret;
	pipe(p);
	ret = fork();	//ret=0
	if(ret==0)
	{
		//child process -> read
		close(p[1]);
		dup2(p[0],0);
		execlp("wc","wc",(char*) NULL);
	}
	else if (ret>0)
	{
		//Parent -> write on pipe
		close(p[0]);
		dup2(p[1],1);
		execlp("ls","ls",(char*) NULL);
	}
	else
	{
		printf("fork Failed");
		exit(0);
	}
	
    return 0;
}
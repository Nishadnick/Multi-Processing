/*

Name : Nishad S. Taksande
Assignment : A06 - WAP to avoid child becoming zombie without blocking parent
Requirements: 

Create a child process avoid it become a zombie.
To avoid zombie we need to call wait(), but this block parent until child terminates.
So we need to use waitpid() with proper arguments (Read man page). 
When child is working parent has to continuously print some message.
When ever child terminates parent has to print child terminated and print exit status of child process
Sample execution:
./nonblock_wait
A child created with pid 1234
parent is running
parent is running
parent is running . .
............................
Child 1234 terminated normally with exit status 0 parent terminating
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/types.h>
#include <sys/wait.h>

  
// Driver code
int main()
{
    int pid, pid1, pid2, wstatus;
  
    // variable pid will store the
    // value returned from fork() system call
    pid = fork();
  
    if (pid > 0) 						//this is the parent process
	{
		//WNOHANG     return immediately if no child has exited.
		//waitpid(): on success, returns the process ID of the child whose state has changed;
       	//if WNOHANG was specified and one or more child(ren) specified by pid exist,
       	//but hv not yet changed state, then 0 is returned. On error, -1 is returned.											
        while(waitpid(pid,&wstatus,WNOHANG)==0)	//simply; when we still get the PID of a process, then it means a child has died.
		{	
			
			printf("Parent is running.");	
			
			printf(".");
			
			printf(".");	
		}
		sleep(0.1);								//we have to wait tactically
		if (WIFEXITED(wstatus)==1)
		{
       
            printf("\nchild with pid = %d is no more\n", pid);
			printf("Exit status %d\n",WEXITSTATUS(wstatus));
        }
        else 
		{
     
		}	        
    }
	else 								// If fork() returns 0 then it means it is child process.
	{
	   printf("\nchild process --> pid = %d and ppid = %d\n",getpid(), getppid());
		sleep(0.01);							//child should stay for sometime till parent could print some statuses
    }  
    return 0;
}
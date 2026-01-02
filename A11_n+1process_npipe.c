#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <signal.h>
int k,i;						//index var used for exec

// Driver code
int main(int argc,char* argv[])
{
    int pid, pid1, pid2,pipes=0;
	int read_fd,wr_fd,pip_indx[10],ind=0;
	
	if(argc<2)
	{
		printf("No PIPE\n");
		return 0;
	}
	
  	for(i=0;argv[i]!=NULL;i++)
	{
		if(strcmp(argv[i],"|")==0)
		{
			pipes++;				//count the pipes argv[a b | d e f | g | i]   pip_indx[2,6,8]			
			argv[i]='\0';			//replacing | with NULL
			pip_indx[ind]=i;			//saving the index where | is found
			ind++;
		}		
	}
  	printf("pip_indx  %d  \n",pip_indx[0]);
	printf("pip_indx  %d  \n",pip_indx[1]);
	printf("pip_indx  %d  \n",pip_indx[2]);
	printf("argc %d  argv  %s  \n",argc,(argv[argc]));
	printf("argv 1 %s  \n",*(argv+1));
	printf("pip_indx %d argv  %s  \n",pip_indx[0]+1,argv[pip_indx[0]+1]);
	printf("pip_indx %d argv  %s  \n",pip_indx[1]+1,argv[pip_indx[1]+1]);
	//printf("pip_indx %d argv  %s  \n",pip_indx[2]+1,argv[pip_indx[2]+1]);
	
	int pipe_fd[2];
	//int j=0;
	//int k=0;
	//ind=0;
	printf("pipe %d \n",pipes);
	for(i=0;i<=pipes;i++)								//run 3 times for 3 childs and 2 pipes  {0,1,2}
	{	
		//k++;
		printf("for  ind k %d \n",k);
		
		pipe(pipe_fd);
		//read_fd=0;
		//read_fd=pipe_fd[0];
		pid=fork();
		
		if(pid==0)
		{
			if(i==0)							//no pipes
			{	
				//printf("1 if i==0\n");	
				if((dup2(pipe_fd[1],1))==-1)
				//if((dup2(wr_fd,1))==-1)
				{
					//printf(" if ");
					printf("ERROR:1 DUP2 WRITE\n");
				}
				//else
				{
					close(read_fd);
					//close(wr_fd);
					//close(pipe_fd[0]);
					close(pipe_fd[1]);
					//printf("i=0 %s\n",argv[1]);
					//k++;
					execvp(argv[1],argv+1);
					fprintf(stderr, "Failed to execute \n");
    				exit(1);
					//printf(" if  | %d \n",ind);					
				}	
			 	//ind++;
				
				//printf("if ind %d",ind);
				//return 0;
			}			
			else if(i>0 && i<pipes)								//in between
			{
				//printf("1 else i between\n");
				if((dup2(read_fd,0))==-1)
				//if((dup2(pipe_fd[0],0))==-1)
				{
					printf("ERROR:2 DUP2 READ\n");
				}
				
				if((dup2(pipe_fd[1],1))==-1)
				//if((dup2(wr_fd,1))==-1)
				{
					printf("ERROR:2 DUP2 WRITE\n");
				}
				close(read_fd);
				//close(wr_fd);
				//close(pipe_fd[0]);
				close(pipe_fd[1]);
				//printf("i=between %s\n",argv[pip_indx[k]+1]);
				
				execvp(argv[pip_indx[k]+1],argv+pip_indx[k]+1);
				k++;
				fprintf(stderr, "Failed to execute \n");
    			exit(1);
				//printf("else   | %d \n",ind);
				//ind++;
				
				//return 0;
			}			
			else if(i==pipes)					//last pipe			
			{
				//printf("1 else if i==pipes\n");
				if((dup2(read_fd,0))==-1)
				//if((dup2(pipe_fd[0],0))==-1)
				{
					printf("ERROR:3 DUP2\n");
				}
				//else
				{
					close(pipe_fd[1]);
					close(read_fd);
					//close(wr_fd);
					close(pipe_fd[0]);
					
					//printf("i=pipes %s\n",argv[pip_indx[k]+1]);
					
					execvp(argv[pip_indx[k]+1],argv+pip_indx[k]+1);
					k++;
					fprintf(stderr, "Failed to execute \n");
    				exit(1);
					//printf(" elseif  | %d \n",ind);							
				}
			}	
		}
		//else		//parent			//cannot be else part as we need to close the FD's and free the memory everytime
		//{
		/*if(i==pipes)					//last pipe			
			{
				dup2(read_fd,0);
				close(pipe_fd[1]);
				close(read_fd);
					//close(wr_fd);
					//close(pipe_fd[0]);
				
					//printf("i=pipes %s\n",argv[pip_indx[k]+1]);
				execvp(argv[pip_indx[k]+1],argv+pip_indx[k]+1);
					fprintf(stderr, "Failed to execute \n");
    				exit(1);
					//printf(" elseif  | %d \n",ind);							
			}*/
		
		
		//k++;
			close(read_fd);
			//close(wr_fd);
			//close(pipe_fd[0]);	
			close(pipe_fd[1]);				
			read_fd=pipe_fd[0];			//after write , this is the transefr to read newly in next pipe
			//wr_fd=pipe_fd[1];
			//pipe_fd[0]=read_fd;
			wait(NULL);					//wait to end every child process
		//}	
	}
    return 0;
}	

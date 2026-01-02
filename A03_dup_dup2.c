/*
Name: Nishad S. Taksande
Assignment: A03 - WAP to understand usage of dup and dup2 system calls
Requirement: 
Using dup or dup2 redirect printf out to a given file instead of printing to stdout.
Pass the file name using command-line arguments.
Try using both system calls (dup and dup2).
Sample Execution:
./dup_dup2 f1.txt
Print this message into STDOUT

Note : printf() should be diverted on file and one on STDOUT
*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <errno.h>
// Driver code
int main(int argc, char *argv[])
{
    
	int fs,fd,fd2,fd3,fd_out;
/* fd	ptr to
	0	stdin
	1	stdout
	2	stderr
	3	newfile
	4	newfile2
	*/
	if(argc < 2 || argc >2)
	{
		printf("Invalid no. of arguments");
		return (-1);
	}
    
	char buff[20];
	fd_out=dup(1);										//the identitly of stdout is given to fd_out
	printf("Messaege no 1\n");							//message on stdout
	printf("1 fd_out=%d\n",fd_out);						//this also on stdout
	close(1);											//stdout is closed and digit 1 is available
	printf("2 fd_out=%d\n",fd_out);						//nothnig is printed on stdout till 1 is free and not allocated
	fd2=open(argv[1],O_EXCL | O_CREAT| O_WRONLY,0777);	//this becomes 1 automatically as digit 1 is available and 
														//power of stdout is given to fd2
	printf("3 fd_out=%d\n",fd_out);						//everything on stdout will now go to new file 
	printf(" fd2=%d\n",fd2);							//this also goes into file
	fd3=dup2(fd2,1);									//makes copy of fd2 into fd3 with digit 1, so this automatically 
														//has 2nd variable arg close if it was open		
	printf("new fd2=%d and fd3=%d\n",fd2,fd3);			//	1 	1
	dup2(fd_out,1);
	//read(fd2,buff,10);								//not needed
	//write(fd_out,buff,10);

	dup2(fd_out,1);										//here we are re storing the identity of stdout to digit 1
	printf("is this on screen?\n");						//hence this message will go to stdout like regular command	
	printf("yes! but fd2=%d   and fd3=%d\n",fd2,fd3);	//		1	1
    return 0;
}


//	printf("Messaege no 1\n");
//	close(1);				//we closed 1 so this didit is available now
	
//   	fd = open(argv[1], O_WRONLY | O_CREAT | O_EXCL, 0666);			//as we closed fd=1 hence now this fd=1
//	//dup(fd);		//capy of fd will be made to a new (lowest available) digit 
//	printf("This goes into file with %d",fd);
	
/*
Name: Nishad S. Taksande
Assignment: A01 - Implement a cp(copy) command with –p option
Requirements:

Copy source file to destination file which passed through cmd-line arguments. After copying both files  must have equal size, even it’s a zero sized file.  Eg:  ./my_copy source.txt dest.txt
If arguments are missing show the usage (help) info to use
Implement a my_copy() function where you have to pass two file descriptors. Int my_copy(int source_fd, int dest_fd);
 If –p option passed copy permissions as well to destination (refer ‘fstat’ man page).  Eg: - ./my_copy –p source.txt dest.txt.
If the destination file is not present then create a new one with given name. In case if it is present show a confirmation from user to overwrite. Eg: - ./my_copy source.txt destination.txt .File  “destination.txt” is already exists. Do you want to overwrite (Y/n)
If user type ‘Y/n’ or enter key overwrite the destination with new file. In n/N don’t overwrite and exit from program.
Program should able handle all possible error conditions.

Sample execution:

When no arguments are passed ./my_copy Insufficient arguments
Usage:- ./my_copy [option]  
When destination file is not exists ./my_copy source.txt dest.txt . New dest.txt file is created and source.txt file will be copied to dest.txt file
 When destination file exists ./my_copy source.txt dest.txt File “dest.txt” is already exists. Do you want to overwrite (Y/n)
When –p option passed ./my_copy –p source.txt dest.txt Permissions also copied from source file to destination file
*/

#include <unistd.h>
#include <sys/mman.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <errno.h>

void copy(int fs,int fd)
{
		//number of bytes read is returned (zero indicates end of
       //file),  and the file position is advanced by this number.
		int count=0;
		char std_buff[30];
	printf("copy func\n");
	while(count=(read(fs, std_buff, 30)))					//buff contans the text from source file
	{														//read return On success, the number of bytes read is returned
		if(write(fd, std_buff, count) == -1)				//buff transfers the text
		{
			perror("write :\n");
			exit(1);
		}		
	}
	printf("FIle Is copied\n");
}
// Driver code
int main(int argc, char *argv[])
{
    struct stat statbuf;							//specifcally used to store status or permission of file
	int fs,fd;				//fd source & destintion
	int i,s_var,d_var,p_flag;
	char buff[30],choice;			//for strings
	
	if(argc==3 && (strcmp(argv[1],"-p")!=0)	)			//option -p not given
	{
		i=1;			//this is src and dest is i+1
		p_flag=0;
		//s_var=1;
		//d_var=2;
	}
	else if(argc==4 && (strcmp(argv[1],"-p")==0))		//oprion -p is given
	{
		i=2;			//this is src and dest is i+1
		p_flag=1;
		//s_var=2;
		//d_var=3;
	}
	else
	{
		//printf("Error: Insufficient arguments");
		perror("Error: Insufficient arguments\n");
	  	return 1;
	}
	
	fs =  open(argv[i],O_RDONLY);					//opening source file
	if(fs == -1)
	{
	  perror("Open system call failed\n");
	  return 1;
	}
	printf("The value of file descriptor is %d\n",fs);
	write(fd3,);
	
	
	// O_EXCL Ensure that this call creates the file: if this flag  is  
	//specified  in  conjunction with O_CREAT, and pathname already exists,
    //then open() fails with the error EEXIST.
	fd = open(argv[i+1], O_WRONLY | O_CREAT | O_EXCL, 0666);	//opening Destination file
	if (fd == -1)						//if this is -1 then open() generates 'errno' 
	{									
		if(errno==EEXIST)								//errno EEXIST pathname already exists and O_CREAT and O_EXCL were used.
		{
			printf("File “%s” is already exists. Do you want to overwrite (Y/y/N/n)\n",argv[i+1]);
			scanf("%c",&choice);
			if(choice=='y' || choice=='Y')
			{
				if(p_flag==1)								//permission flag
				{			
					fstat(fs, &statbuf);					//this will copy the stats of source file line no. 79
					fchmod(fd, statbuf.st_mode);
					printf("Permissions also copied from source file to destination file\n");
				}
				fd = open(argv[i+1], O_WRONLY | O_TRUNC , statbuf.st_mode);
				copy(fs,fd);
				printf("fd = %d\n", fd);
			}
			else								//choice ==n/N
			{
				printf("File not to be copied\n");
			}
		}
		else								//simply cannot open due to other error
		{
			perror("write :\n");
			exit(1);
		}
		
	}
	else										//when file does'nt already exixst
	{
		if(p_flag==1)								//permission flag
		{			
			fstat(fs, &statbuf);					//this will copy the stats of source file
			fchmod(fd, statbuf.st_mode);
				printf("Permissions also copied from source file to destination file\n");
		}
		copy(fs,fd);			//fucntion to copy contents of file
	}
	printf("fd = %d\n", fd);
	

	close(fs);					//closing
	close(fd);
    return 0;
}
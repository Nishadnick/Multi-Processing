/*
Name: Nishad S. Taksande
Assignment: A02 - Implement a wc(word count) command with –l –w -c options
Requirements:
Count the number of words, lines and characters(bytes) from files passed through command line. If more than one files passed, print individual count values and file name + calculate the total of all values and print at the end.
If no file are passed wc will read from std input till end of file(Ctrl + D) then count lines, words and characters(bytes).
Implement a word_count() function where you have to pass fd and 3 integer addresses(pass by refference). Int word_count (int fd, int *lines, int *words, int *bytes);
Word_count function will read from the fd and calculates lines, words and bytes, then stores into respective addresses passed (don’t print values inside function).
Main function will open the files in a loop and call word_count function depends upon number of files passed. Print values after calling functions in main.
Eg: - ./word_count file1.txt file2.txt
for(I = 0; I < 2; i++)
{
               . . fd = open(…);
               word_count(fd, &lines, &words, &bytes);
                print_values(…);
. . }
Print_total(…);
If options passed [ -l –w –c ] print only respective values.
Program should able to handle all possible error conditions.

Sample execution:
When no arguments or file is  passed 
./word_count
Hai hello world
1 3 16 lines words characters
    Reads from stdin till EOF (ctrl + d) and count lines words and bytes.
2. When one file passed
./word_count file.txt
 10 20 45
     Reads from file till EOF (ctrl + d) and count lines words and bytes.
3.When Mutilple files are passed
./word_count f1.txt f2.txt
5 7 40 f1.txt
3 4 10 f2.txt
8 11 50 total
3. When options passed (-l, -w, -c).
./word_count file.txt –l –w
10 20
     Prints according to given option. Option combination also should work.(Use getopt function )
	 */


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>


int flag_l=0,flag_w=0,flag_c=0,i;
int chars,lines,words,tot_chars,tot_lines,tot_words;
int l_w_c(int fd, char * str)			//this will run 1 time for each file
{
	char buff,count,new;
	count++;								//no of calls to this function is the no. of files
	chars=0;lines=1;words=0;				//re-initalise for every call
	//printf("DOEN\n");
	while((new=read(fd,&buff,1))>0)	//1char ata timeself traversing with no error or blank file
	{									//condition for counting chars itself
		chars++;
		///printf("GOOO \n");
		//printf("%d\n",chars);
		tot_chars++;
		
		if(buff==' '||buff=='\t')		//condition for counting words
		{
			tot_words++;
			words++;
		}
		if(buff=='\n' && fd!=0)					//condition for counting lines
		{
			tot_lines++;
			lines++;
		}
		//printf();
		if(buff=='\n' && fd==0)						//this will specifcally chk for '\n' in stdin
		{
			printf(" %d %d %d \n",lines,words+1,chars);
		}
	}

	
	if(flag_l==0 && flag_w==0 && flag_c==0)			//this function call is for current run
	{
		//printf(" %d %d %d \n",0,0,0);
		printf(" %d %d %d \n",lines,words+1,chars);
	}
	else
	{
		if(flag_l==1)
		{
			printf(" %d ",lines);
			//printf(" 1file ");
		}
		if(flag_w==1)
		{
			printf(" %d ",words+1);				//cannot count the last word so adjusting
		}
		if(flag_c==1)
		{
			printf(" %d ",chars);
		}			
	}
	printf(" %s \n",str);

	if(count>1)									////this function call is for multiple files
	{
		if(flag_l==0 && flag_w==0 && flag_c==0)
		{
			//printf(" %d %d %d \n",0,0,0);
			printf(" %d %d %d \n",lines,words+count,chars+count);
		}
		else
		{
			if(flag_l==1)
			{
				printf(" %d ",tot_lines+count);
			}
			if(flag_w==1)
			{
				printf(" %d ",tot_words+count);			//cannot count the last word so adjusting ny no. of counts
			}
			if(flag_c==1)
			{
				printf(" %d ",tot_chars);
			}			
		}
		printf(" Total\n ");
	}
}
// Driver code
int main(int argc, char * argv[])
{

	int fd,opt=0;				//file desc to read
  	
	extern int optind;			//according to man page		//this is the 1st index to the commands after sorting
		//int getopt(int argc, char * const argv[], const char *optstring);
	while((opt = getopt(argc,argv,"lwc"))!=-1)		//getopt() will sort the provided -flags to the beginning
	{
		//printf("%c\n",opt);			//chkng opt
		if(opt=='l')
		{
			flag_l=1;			
		//	printf(" \noption -l\n");
		}
		if(opt=='w')
		{
			flag_w=1;
		//	printf(" \noption -w\n");
		} 
		if(opt=='c')
		{
			flag_c=1;
		//	printf(" \noption -c\n");
		}
		if(opt!='l' && opt!='w' && opt!='c')
		{
			printf("ERROR \n");
		}
	}
	
	if(argv[optind]==NULL)				//if no filename is passed
	{
		//printf("NO FILE \n");
		//fd=dup(0);
		//fd=open(0,O_RDONLY);
		//fd=open(fd,O_RDONLY);
		//l_w_c(fd,"STD Input");
		//l_w_c(fd,"STDIN");
		l_w_c(0,"");
	
		printf("is it done?/n");
	}
	
		
	for(i=optind;i<argc;i++)				//cycle through args or commands
	{
		//printf("%s\n",argv[i]);				//working
		//printf("%d\n",optind);	
		//printf("%d\n",argc);	
		
		fd=open(argv[i],O_RDONLY);			//open files
		if(fd==-1)
		{
			perror("OPEN\n");
			return -1;
		}
		l_w_c(fd,argv[i]);
		
	}
	//int word_count (int fd, int *lines, int *words, int *bytes);
  	close(fd);
    return 0;
}
#include<stdio.h>

int main()
{
	int i,j,len=0;
	char name[10];			//9char
	char name2[10];
	printf("Enter a string\n");
	//for(i=0;i)
	scanf("%s",name);			//seven\0
	
	while(name[len]!='\0')			//for string length
	{
		len++;
	}
	for(i=0,j=len-1;i<len,j>=0;i++,j--)
	{
		name2[j]=name[i];
	}
	 name2[j]='\0';
	 printf("Name = %s\n",name);
	 printf("Name2 = %s\n",name2);
	 return 0;
	 
}
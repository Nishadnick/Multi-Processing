/* FILE: simple_thread.c 
 * Description: 
 */

#include <stdio.h>
#include <string.h>
#include <pthread.h>

void *print_x(void *data)
{
    while(1)
	fputc('X', stdout);
}

void *print_o(void *data)
{
    while(1)
	fputc('O', stdout);
}

int main()
{
    pthread_t tid1, tid2; //Thread IDs
	int var =10;
	int gar=20;
    //Create thread 1. Thread 1 will execute print_x func
    pthread_create(&tid1, NULL, print_x, &var);

    //Create thread 2. Thread 2 will execute print_o func
    pthread_create(&tid2, NULL, print_o, &gar);

   while(1);
}

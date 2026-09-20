#include <pthread.h>
//POSIX threads library
//Brings us pthread_create, pthread_join, etc...
#include <iostream>
#include <unistd.h>

/* A thread is an independent worker running inside a program. Normally, a program runs line by line
using just one main thread. Multi-threading lets you launch multiple workers that run at the same time 
and share the same memory.
 */

/*
#define creates a preprocessor macro, which acts like an automated
find-and-replace before code compiles. Not a variable and not a data type.
Basically before compiling. This searches the file for anything that has these variable terms
and replaces them. Pretty simple
*/
#define NTHREADS 5
#define COUNT 5000


struct info
{
	int value;
	char ch;
};

/*Worker function
Why void*? B/c Pthreads requires all thread functions to take a generic pointer(void*)
and return a generic pointer(void*). This allows pthread_create to accept any data type.
*/

/* What's a generic pointer? A pointer that holds a memory address without
knowing or caring what type of data lives at that address
int* nope. holds an addresss; knows there are 4 bytes representing an int
char* same thing just 1 byte

void* holds an address only. cannot read or modify the value directly until converted
*/

void * change_x(void *x_void_ptr)//function recieve this parameter. it holds a raw memory address
//but since it's a void* we have no clue what is inside that address
{
	//This is the exact task that every thread will run on

	/*info* is the data type. A pointer that holds the memory address of a info struct
	x_ptr is the variable name that holds an an address to an info struct */
	info *x_ptr = (info *)x_void_ptr; 
	/*converts(casts) that generic pointer back into a pointer of an info struct so C++ knows what variables are inside 
	A cast is an expression, not a permanent change
	We catch this expression and store it into a container. */

	// ((info *)x_void_ptr)->ch = 'C' also works in theory
	x_ptr->ch = 'C';
    x_ptr->value = 100;

	return NULL;//ends the thread function without returning any complex status data
}

int main()
{

	static info x[NTHREADS];
	/* an array named x that can hold 5 separte info items
	from x[0] to x[4]. 0,1,2,3,4
	b/c it is declared static, its initial values start zeroed out */
	

	pthread_t tid[NTHREADS];
	/*tid is the variable name short for thread id
	pthread_t is a data type defined by the POSIX threads library.
	pthread_t stands for POSIX thread type. it represents a thread identifier (a unique ID handle for a thread)

	*/

/*	
	int finalX =0;
	for(int i=0;i<NTHREADS;i++)
		finalX = finalX + x[i];
		printf("Initial value of x: %d\n", finalX);


	pthread_create is the function that actually starts a brand new, concurrent thread of execution.
	It takes 4 parameters in this exact order:
		&tid[i], Where to store the Thread ID, a pointer to a pthread_t variable.
		NULL, Thread Attributes
		change_x, the function to run. The name of the function you want the new worker to execute (a function pointer)
		(void *) &x[i], The argument Passed to the function. The data you want to hand to the worker function
	*/	
	for (int i = 0; i < NTHREADS; i++)
	{

		if (pthread_create(&tid[i], NULL, change_x, (void *) &x[i]))
		//if it's a success it returns 0 which is a falsy value. so if(0) it works and skip
		//This is the fork. The single path of our program splits into multiple 
		//concurrent branches running side by side.
		{
			std::cerr << "Error creating thread" << std::endl;
			return 1;
		}
		
	}

	for (int i = 0; i < NTHREADS; i++){
		pthread_join(tid[i], NULL);

		/* What does pthread_join do?
		It pauses main() and forces it to wait until a specifc 
		thread finishes executing.
		tid[i] is the specific thread to wait for.
		NULL, used if we want to capture a return value from the thread function
		Since change_x just returns NULL, passing NULL here tells it to discard any exit status

		The sepereate brances we created from pthread_create is now merged back into the single main path.
		*/
	}
	int finalX = 0;//idk not used
	for(int i = 0 ; i < NTHREADS; i++)
		std::cout << x[i].ch << " " << x[i].value << std::endl;
	return 0;
}

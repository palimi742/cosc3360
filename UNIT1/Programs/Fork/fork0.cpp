#include <iostream>
#include <unistd.h> //The POSIX header that provides the fork().
#include <sys/wait.h> //gives us wait() to pause a parent until a child finishes

/* While threads are workers sharing the same memory inside one program,
fork() creates an entirely new, independent clone of the program with its own
separate memory space.
*/

/* Difference from fork() and pthread_create()?
Fork() duplicates the entire program and gives it private memory
pthread_create() spawns a new worker that shares the same exact memory
*/

int main()
{
  int pid; //process ID
  //Every time fork() runs, the total number of running processes doubles
  //2^n where n is the number of fork() calls. 2^3 = 8

  //A fork() starts right where it is called
  fork();//Parent clones itself, Now 2 processes are running.
  fork();//Both existing processes call fork() and duplicate themselves. Now 4 processes are running.
  fork();//All 4 existing process call fork() and duplicate themselves. Now 8 processes are running.

/* 
  Start:            [P1]
                     |
1st fork:      [P1]    [P2]
               /  \    /  \
2nd fork:   [P1] [P3] [P2] [P4]
            / \   / \  / \  / \
3rd fork:  8 total processes running simultaneously */

  std::cout << "I am a process" << std::endl;
  unsigned short int num = 100;
  std::cout << num << std::endl;
  return 0;
}
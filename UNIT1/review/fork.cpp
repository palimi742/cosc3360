#include <iostream>
#include <unistd.h> //The POSIX header that provides the fork().
#include <sys/wait.h> //gives us wait() to pause a parent until a child finishes
using namespace std;



/* 
I am the parent process
I am the child process 0
I am the child process 1
I am a grandchild process from child process 1
I am the child process 2
*/

//as we can see. 0 1 2. that is 3 child processes.
int main(){
    cout << "I am the parent process" << endl;
    for(int i = 0; i < 3; i++){
        int pid = fork(); //fork() creates a new process
        //fork returns either 0 or 1. 0 means our fork was successful and that we're in the process. 
        //1 means it failed 
        if(pid == 0){
            cout << "I am the child process " << i << endl;
            if(i == 1){ //need to fork again b/c we want a grandchild process
                pid = fork();
                if(pid == 0){//it worked
                    cout << "I am a grand child process from child process " << i << endl;
                    _exit(0); //we're done can exit after we've printed
                }
                wait(nullptr);
            }
            _exit(0);//call it here since we want to exit after the iteration.
        }
        /* Whenever you call a fork you need these 2 things always
        You need to exit. To leave that child process at some point.
        You need to call wait(nullptr) to ensure our process are synchronized */

        wait(nullptr);
        //need to put this after we've printed and outside our if statements
        //called fork 2 times. need 2 wait(nullptr)
    }
}
/* A good strategy would be put if (fork() == 0), put exit inside immediately and wait outside,
so you don't get confused where to put stuff when doing grandchildren*/
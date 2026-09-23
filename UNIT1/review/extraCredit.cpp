// #include <iostream>
// #include <unistd.h> //The POSIX header that provides the fork().
// #include <sys/wait.h> //gives us wait() to pause a parent until a child finishes
// using namespace std;



/* 
I am the parent process
I am the child process 1
I am the child process 2
I am a grandchild process from child process 2
I am the child process 3
I am a grandchild process from child process 3
I am a grandchild process from child process 3
*/

//*Professor Solution
/*
#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
int main()
{
    std::cout << "I am the parent process" << std::endl;
    for (int i=0;i<3;i++)
    {
        int pid = fork();
        if (pid == 0)
        {
            std::cout << "I am the child process " << i+1 << std::endl;
            for (int j=0;j<i;j++)
            {
                pid = fork();
                if (pid == 0)
                {
                    std::cout << "I am a grandchild process from child process " << i+1 << std::endl;
                    _exit(0);
                }
                wait(nullptr); // WAITING INSIDE THE LOOP WE CALL FORK TO PRINT IN ORDER
            }
            _exit(0);
        }
        wait(nullptr); // WAITING INSIDE THE LOOP WE CALL FORK TO PRINT IN ORDER
    }
    return 0;
}
*/

//Rewritting Professor Solution
#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
using namespace std;

int main(){
    cout << "I am the parent process" << endl;
    for(int i = 1; i <= 3; i++){
        if(fork() == 0){
            cout << "I am the child process " << i << endl;
            for(int j = 1; j < i; j++){
                if(fork() == 0){
                    cout << "I am a grandchild process from child process " << i << endl;
                    _exit(0);
                }
                wait(nullptr);
            }
            _exit(0);
        }
        wait(nullptr);
    }
}
#include <iostream>
#include <unistd.h> //The POSIX header that provides the fork().
#include <sys/wait.h> 
//gives us wait() to pause a parent until a child finishes
using namespace std;


// if(i == 0){
//     if(fork() == 0){
//         cout << "I am the grandchild for process " << i << endl;
//         _exit(0);
//     }
//     wait(nullptr);
// }
// if(i == 1){
//     if(fork() == 0){
//         cout << "I am the grandchild for process " << i << endl;
//         _exit(0);
//     }
//     wait(nullptr);
// }
// if(i == 3){
//     if(fork() == 0){
//         cout << "I am the grandchild for process " << i << endl;
//         _exit(0);
//     }
//     wait(nullptr);
// }
// if(i == 4){
//     if(fork() == 0){
//         cout << "I am the grandchild for process " << i << endl;
//         _exit(0);
//     }
//     wait(nullptr);
// }
int main(){
    cout << "I am the parent process" << endl;
    for(int i = 0 ; i < 6; i++){
        if(fork() == 0){
            cout << "I am the child process " << i << endl;

            if(i == 0 || i == 1 || i == 3 || i == 4){
                if(fork() == 0){
                    cout << "I am the grandchild for process " << i << endl;
                    _exit(0);
                }
                wait(nullptr);
            } //this works too
            _exit(0);
        }
        wait(nullptr);
    }
}
//Even vs Odds
/*
I am the parent process 
I am the child process 0
I am the grandchild for process 0
I am the child process 1
I am the grandchild for process 1
I am the child process 2
I am the child process 3
I am the grandchild for process 3
I am the child process 4
I am the grandchild for process 4
I am the grandchild for process 4
I am the child process 5
*/
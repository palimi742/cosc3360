/* EXAM 2 PRACTICE
Complete the following C++ program to gurantee that only one person at a time will be in the house, alternating between a 
Rincon family member and a Castro family member (starting with Rincon family member). Your program will receive from
STDIN the number of people (npeople). The number of Rincon family members is ceil(npeople / 2) and the number of Castro
family members is npeople - the number of Rincon family members.

For npeople = 5, the number of Rincon family members is 3 and the number of Castro family members is 2.

Expected ouput:
RINCON member inside the house
RINCON member inside the house
CASTRO member inside the house
CASTRO member inside the house
RINCON member inside the house
RINCON member inside the house
CASTRO member inside the house
CASTRO member inside the house
RINCON member inside the house
RINCON member inside the house

NOTES
1.) You must create one thread per family member
2.) If you decide to use named POSIX semaphores, make sure that you select a unique name for your semaphores.
3.) You can add as many variables as needed.
4.) Also allowed as many global variables as needed

For example:
---------------------------------------------
Input | Result
---------------------------------------------
5   | RINCON member inside the house
    | RINCON member inside the house
    | CASTRO member inside the house
    | CASTRO member inside the house
    | RINCON member inside the house
    | RINCON member inside the house
    | CASTRO member inside the house
    | CASTRO member inside the house
    | RINCON member inside the house
    | RINCON member inside the house
--------------------------------------
*/
#include <pthead.h>
#include <iostream>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <semaphore.h>
#include <fcntl.h>

static pthrad_mutex_t bsem;
static pthread_cond_t rincon = PTHREAD_COND_INITALIZER;
static pthread_cond_t castro = PTHREAD_COND_INITALIZER;

int main(){
    int nmembers;
    std:: cin >> nmembers;
    pthread_mutex_init(&bsem, NULL); // Initalize access to 1
    pthread_t *tid = new pthread_t[nmembers];
    char **family = new char *[nmembers];
    for(int = 0; i < nmembers; i++){
        family[i] = new char[20];
    }
    for(int i = 0; i < nmembers; i++){
        // Write the code to call pthread_create
    }
    // Wait for the other threads to finish.
    for(int i = 0; i < nmembers; i++){
        pthread_join(tid[i], NULL);
    }
    for(int i = 0 ; i < nmembers; i++){
        delete[] family[i];;
    }
    delete [] family;
    delete[] tid;
    return 0;
}
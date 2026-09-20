#include <thread> //Do not use this library for PA1. 

#include <iostream>
using namespace std;
#include <pthread.h> //We will use this library in COSC 3360

#include <sys/types.h> //Include the data type for ....

//For exam 1 will be given something like with pthread create and join. 09/08/26

void * print_thread_id(void *ptr){

    int thread_number = *((int *)ptr);
    cout << "Thread #:" << thread_number << endl; //Prints out of order. Not good
    return nullptr; 

    //we need to know the thread id from i
    //we need to cast it
}



int main(){
    int nthreads;
    cin >> nthreads; //user input of n threads

    //pthread_t tid[nthreads] //Don't want to do this because its a variable length array
    //pthread_t is the type i believe

    pthread_t *tid = new pthread_t[nthreads];


    for(int i = 0 ; i < nthreads ; i++){
        if(pthread_create(&tid[i], nullptr, print_thread_id, (void *)&i) != 0){
            cerr << "Cannot create the child thread" << endl; //gulp
            exit(1);
        }
    }

    for(int i = 0; i < nthreads; i++){
        pthread_join(tid[i], nullptr);
    }

    if(tid != nullptr){
        delete [] tid; //memory leak prevention
    }

    return 0;
}


/*
Each thread recieves a different address.
dont do create & join inside a loop i think
or join inside the loop of create

For exam 1 2 prgrogamming questions Something like 09/08/2026

*/
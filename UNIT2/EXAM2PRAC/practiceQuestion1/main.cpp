/*
EXAMPLE
You are given a postive integer x. Create a thread for each digit
inside x (for example 4723 would have 4 threads for '4' '7' '2' '3').

Assign each child thread a counter starting from 0 and incrementing by 1 for each
thread ('4' = thread 0, '7' = thread 1, '2' = thread 2, '3' = thread 3)

Print out the threads in the order of their index (so print out value of thread 0,
then thread 1, then thread 2, and then thread 3).

For a value of 4723, your output should be 5733
For a value of 1234, your output should be 1335

NOTE: The print section can not be inside a critical section
*/

#include <pthread.h>
#include <iostream>
#include <string>

struct infoFromMain
{
    int threadID;
    int digit;
};

static pthread_mutex_t bsem;                              // Mutex semaphore
static pthread_cond_t waitTun = PTHREAD_COND_INITIALIZER; // Condition variable to control the turn
static int turn = 0;                                      // value to control which child thread enters the critical section

void *printDigit(void *void_ptr)
{
    // Write the implementation of the printDigit function here
    struct infoFromMain *info = (struct infoFromMain *)void_ptr;

    if (info->digit % 2 == 0)
    {
        (info->digit)++;
    }
    // entering critical section
    pthread_mutex_lock(&bsem);

    // creating a conditional that if its not threads turn to print then wait
    while (turn != info->threadID)
    {
        // if it is not the threads turn, then wait.
        pthread_cond_wait(&waitTun, &bsem);
    }

    // exiting critical section
    pthread_mutex_unlock(&bsem);

    std::cout << info->digit;

    // entering critical section
    pthread_mutex_lock(&bsem);
    turn++;
    pthread_cond_broadcast(&waitTun);
    pthread_mutex_unlock(&bsem);
    // exiting critical section

    return nullptr;
}

int main()
{
    std::string input;
    std::cin >> input;

    int nThreads = input.size(); // initialize the number of threads variables
    pthread_t *tid = new pthread_t[nThreads];
    infoFromMain *arg = new infoFromMain[nThreads];

    pthread_mutex_init(&bsem, nullptr); // Initialzing bsem

    for (int i = 0; i < nThreads; i++)
    {
        arg[i].threadID = i;           // initialize the threadID based on the question's specifications
        arg[i].digit = input[i] - '0'; // converts it its ASCII value
        // assign the digit for each child thread based on the question's specificatoins

        if (pthread_create(&tid[i], nullptr, printDigit, &arg[i]))
        {
            fprintf(stderr, "Error creating thread\n");
            return 1;
        }
    }
    for (int i = 0; i < nThreads; i++)
    {
        pthread_join(tid[i], nullptr);
    }
    if (arg != nullptr)
    {
        delete[] arg;
    }
    if (tid != nullptr)
    {
        delete[] tid;
    }
    return 0;
}
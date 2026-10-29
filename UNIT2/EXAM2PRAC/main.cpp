#include <pthread.h>  // Threads, mutexes, condition variables
#include <iostream>   // std::cin, std::cout
#include <string.h>   // strcpy, strcmp
#include <stdlib.h>   // exit, EXIT_FAILURE
#include <unistd.h>   // usleep
#include <semaphore.h> // Not used in this solution
#include <fcntl.h>     // Not used in this solution

// GLOBAL VARIABLES: shared by all threads.

// A mutex protects shared variables from simultaneous access.
// Initialize it in main before creating threads.
static pthread_mutex_t bsem;

// Two separate waiting groups:
// Rincon members wait on rincon.
// Castro members wait on castro.
//
// A condition variable is NOT a lock.
// It lets a thread sleep until shared state may have changed.
static pthread_cond_t rincon = PTHREAD_COND_INITIALIZER;
static pthread_cond_t castro = PTHREAD_COND_INITIALIZER;

// Rincon gets the first turn.
//
// "RINCON" needs 7 characters including the terminating '\0'.
// "CASTRO" also needs 7, so either name fits in this array.
static char turn[] = "RINCON";

// Tracks whether somebody is currently inside the house.
//
// This is different from the mutex:
// The mutex protects checks and updates.
// busy reserves the house even while the mutex is unlocked.
static bool busy = false;


// Every family member runs this function in its own thread.
//
// pthread_create passes the fourth argument into family_void_ptr.
// Here, that argument points to a string such as "RINCON".
void *access_one_at_a_time(void *family_void_ptr)
{
    // ENTERING CRITICAL SECTION.
    // If another thread holds bsem, wait until it unlocks.
    pthread_mutex_lock(&bsem);

    // Local array: every thread has its own copy of fam.
    char fam[20];

    // Convert the generic void* argument into a character pointer,
    // then copy the family name into this thread's local array.
    strcpy(fam, (char *)family_void_ptr);

    // strcmp(a, b) returns 0 when the strings are equal.
    //
    // Wait if EITHER:
    // 1. Somebody is already inside, OR
    // 2. It is the other family's turn.
    //
    // Use WHILE, not IF:
    // After waking up, the thread must check again.
    // A wakeup does not guarantee that entry is allowed.
    while (busy == true || strcmp(fam, turn) != 0)
    {
        if (strcmp(fam, "RINCON") == 0)
        {
            // Atomically:
            // 1. Release bsem.
            // 2. Wait on the Rincon condition variable.
            //
            // Releasing bsem lets other threads change the state.
            //
            // Before this call returns, it reacquires bsem.
            // The while condition is then checked again.
            pthread_cond_wait(&rincon, &bsem);
        }
        else
        {
            // Same behavior, but wait with the Castro group.
            pthread_cond_wait(&castro, &bsem);
        }
    }

    // Getting here means:
    // - The house is empty.
    // - It is this family's turn.
    // - This thread holds the mutex.
    //
    // Reserve the house BEFORE releasing the mutex.
    busy = true;

    std::cout << fam
              << " member inside the house"
              << std::endl;

    // EXITING CRITICAL SECTION.
    //
    // Other threads can now acquire bsem, but they cannot enter
    // the house because busy remains true.
    pthread_mutex_unlock(&bsem);

    // Simulate spending time inside the house.
    // 100 microseconds = 0.0001 seconds.
    //
    // This sleep does NOT enforce the ordering.
    // busy, turn, and the mutex enforce it.
    usleep(100);

    // ENTERING THE NEXT CRITICAL SECTION.
    // Lock before changing shared busy and turn.
    pthread_mutex_lock(&bsem);

    std::cout << fam
              << " member leaving the house"
              << std::endl;

    // The house is now available.
    busy = false;

    if (strcmp(turn, "RINCON") == 0)
    {
        // A Rincon member just finished.
        // Give the next turn to Castro.
        strcpy(turn, "CASTRO");

        // Wake one thread waiting in the Castro group.
        //
        // Any Castro member is suitable: this problem requires
        // family alternation, not a specific member order.
        //
        // The awakened thread must acquire bsem before its
        // pthread_cond_wait can return.
        pthread_cond_signal(&castro);
    }
    else
    {
        // A Castro member just finished.
        // Give the next turn to Rincon.
        strcpy(turn, "RINCON");

        // Wake one waiting Rincon member.
        pthread_cond_signal(&rincon);
    }

    // EXITING CRITICAL SECTION.
    // A waiting thread can now acquire the mutex and check entry.
    pthread_mutex_unlock(&bsem);

    // signal wakes at most one waiting thread.
    // broadcast wakes all threads waiting on that condition.
    //
    // Neither stores a notification if nobody is waiting.
    // That is okay here: future arrivals check busy and turn.

    // This thread has finished its work.
    return NULL;
}


int main()
{
    int nmembers;
    std::cin >> nmembers;

    // Initialize the mutex before any child thread uses it.
    //
    // NULL means default mutex attributes.
    // This is a mutex initialization, not a semaphore count of 1.
    pthread_mutex_init(&bsem, NULL);

    // One pthread_t slot for each member.
    // pthread_create stores each thread's identifier here.
    pthread_t *tid = new pthread_t[nmembers];

    // Array of pointers, one family-name string per member.
    char **family = new char *[nmembers];

    for (int i = 0; i < nmembers; i++)
    {
        // Allocate separate storage for each thread's name.
        // Keep it alive until that thread has finished.
        family[i] = new char[20];
    }

    for (int i = 0; i < nmembers; i++)
    {
        if (i % 2 == 0)
        {
            // Even indices: 0, 2, 4, ...
            strcpy(family[i], "RINCON");
        }
        else
        {
            // Odd indices: 1, 3, 5, ...
            strcpy(family[i], "CASTRO");
        }

        // For 5 people:
        // index:   0       1       2       3       4
        // family: Rincon  Castro  Rincon  Castro  Rincon
        //
        // This gives Rincon the extra member when n is odd.
        //
        // Creation order does NOT guarantee execution order.
        // The worker function enforces family alternation.

        // pthread_create arguments:
        // 1. &tid[i]: where to store the new thread's ID.
        // 2. NULL: use default thread attributes.
        // 3. access_one_at_a_time: function the thread runs.
        // 4. family[i]: argument passed into that function.
        //
        // Returns 0 on success; nonzero means an error.
        if (pthread_create(
                &tid[i],
                NULL,
                access_one_at_a_time,
                (void *)family[i]))
        {
            // Stop the program if creation fails.
            // A missing family member could otherwise leave
            // another thread waiting forever for its turn.
            std::cerr << "Error creating thread" << std::endl;
            exit(EXIT_FAILURE);
        }
    }

    // Wait for every child thread to finish.
    //
    // Joining in index order does NOT determine print order.
    // It only controls when main continues.
    for (int i = 0; i < nmembers; i++)
    {
        pthread_join(tid[i], NULL);
    }

    // All threads have finished, so their argument strings
    // can now be safely deleted.
    for (int i = 0; i < nmembers; i++)
    {
        delete[] family[i];
    }

    // Delete the arrays themselves.
    delete[] family;
    delete[] tid;

    return 0;
}
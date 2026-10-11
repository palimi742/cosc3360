/*
The multithreaded program to count the unique characters in a word.
You must complete the program below (using POSIX threads) that creates n threads (where n is the number of words received as input) to determine the number of unique characters in each word read from STDIN.

The input of the program will be n single strings with the input words: 
UH
Computer
Science
Department
Each child thread receives from the main thread the following information:
A string with the assigned word (std::string).
A pointer to an integer value to store the number of unique characters in the assigned word (int *).
Given the previous input, the expected output is:
Word: UH, Number of unique characters: 2
Word: Computer, Number of unique characters: 8
Word: Science, Number of unique characters: 5
Word: Department, Number of unique characters: 8
Notes: 
Use the comments in the provided template file to complete your solution.
Do not modify the definition of the info_from_main structure. A 100 % penalty will be applied to your solution if you change the info_from_main definition.
For the main function, you must only initialize the requested variables and call pthread_create and pthread_join. Do not modify the rest of the main function.
Not using POSIX threads will result in a 100% penalty.
You can assume the input will always be valid.
Rubric: 
Calling pthread_create and pthread_join correctly: 2.5 points (all-or-nothing).
Initializing the requested variables in main: 2.5 points (all-or-nothing).
Writing the thread function: 15 points (all-or-nothing).
For example:

Input	Result
UH
Computer
Science
Department
Word: UH, Number of unique characters: 2
Word: Computer, Number of unique characters: 8
Word: Science, Number of unique characters: 5
Word: Department, Number of unique characters: 8


MY SOLUTION: 0 / 100

#include <pthread.h>
#include <iostream>
#include <string>
#include <vector>
using namespace std;
DO NOT MODIFY THIS STRUCTURE

struct info_from_main
{
  std::string word;
  int *n_unique_chars;
};

Write the thread function here
void *thread_function(void * void_ptr){
    info_from_main *ptr = (info_from_main *) void_ptr;
    int counter = 0;
    ptr->n_unique_chars = &counter;
    for(char c: ptr->word){
        if(c == ptr->word[c]){
        }
    }
    ptr->n_unique_chars = counter; keep running into segmentation fault
    int counter = 0;
    for(int i = 0; i < *ptr->n_unique_chars; i++){
        for(int j = 0; j < ptr->word.length(); j++){
            if(ptr->word[i] == *ptr->word[j]){
                counter++;
            }
        }
    }
    *ptr->n_unique_chars = counter;
    return NULL;

}


int main()
{
  std::vector<std::string> input;
  std::string temp_word;
  while (std::getline(std::cin, temp_word))
  {
      input.push_back(temp_word);
  }
  int n_threads = input.size(); // Initialize n_threads based on the input.
  std::vector<int> result(n_threads); // Vector to store the unique number of unique values for in the input words
  std::vector<info_from_main> arg(n_threads); // Vector to pass the information to the child thtreads
  std::vector<pthread_t> tid(n_threads); // Vector to store the TIDs
  
  for (int i = 0; i < n_threads; i++)
  {
    arg.at(i).word = input.at(i);
    arg.at(i).n_unique_chars = &result.at(i);// address to store the number of unique characters in the assigned word
    if (pthread_create(&tid[i], NULL, thread_function, &arg))
    {
      fprintf(stderr, "Error creating thread\n");
      return 1;
    }
  }

 Call pthread_join here (as many times as needed)
  for(int i = 0; i < n_threads; i++){
      pthread_join(tid[i], NULL);
  }

  for (int i = 0; i < n_threads; i++)
  {
    std::cout << "Word: " << input.at(i) << ", ";
    std::cout << "Number of unique characters: " << result.at(i) << " " << std::endl;
  }
  return 0;
}
*/
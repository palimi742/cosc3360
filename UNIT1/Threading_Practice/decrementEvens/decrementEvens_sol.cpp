#include <iostream>
#include <vector>
#include <string>
#include <sstream>

#include <pthread.h>
#include <unistd.h>

using namespace std;

struct arguments{
  int input;
  int output;
};


void* decrementEvens(void* arg_ptr){
  //dereference the arg_ptr
  struct arguments* dereferenced = (struct arguments*)arg_ptr;

  //decrement the number if even
  if (dereferenced->input % 2 == 0){ //check if the input is even
    dereferenced->output = dereferenced->input-1;
  }
  else{
    dereferenced->output = dereferenced->input;
  }

  return nullptr;
}

int main(){
  vector <int> nums;
  string strNum;

  cin >> strNum;

  for (int i=0; i<strNum.length(); i++){
    nums.push_back(strNum[i] - '0');
  }

  //problem begins here
  struct arguments args[nums.size()]; //set the size of args
  pthread_t tid[nums.size()]; //set the size of threads

  for (int i=0; i<nums.size(); i++){ //loop 4 times with the example of "1234"
    args[i].input = nums[i]; //set the inputs into individual argument
    //pthread_create here
    pthread_create(&tid[i], NULL, decrementEvens, &args[i]);
  }

  for (int i=0; i<nums.size(); i++){ //loop 4 times as well to pthread_join
    //pthread_join here
    pthread_join(tid[i], NULL);
  }

  for (int i=0; i<nums.size(); i++){
    cout << args[i].output << " ";
  }
}
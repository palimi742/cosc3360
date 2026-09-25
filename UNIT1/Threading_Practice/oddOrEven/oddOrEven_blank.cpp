#include <iostream>
#include <vector>
#include <string>
#include <sstream>

#include <pthread.h>
#include <unistd.h>

using namespace std;

struct arguments{
  int input;
  string output;
};


void* oddOrEven(void* arg_ptr){
  // Fill out Thread function

}

int main(){
  vector <int> nums;
  string strNum;

  cin >> strNum;

  for (int i=0; i<strNum.length(); i++){
    nums.push_back(strNum[i] - '0');
  }

  struct arguments args[strNum.length()]; //set the size of args
  pthread_t tid[nums.size()]; //set the size of threads

  //example: "1234"
  //vector - {1, 2, 3, 4}
  for (int i=0; i<nums.size(); i++){ //loop 4 times with the example of "1234"
    args[i].input = 0; /* What value will go here as an input for the arguments array? 0 IS A PLACE HOLDER*/
    //pthread_create here

  }

  //pthread_join here


  for (int i=0; i<nums.size(); i++){
    cout << args[i].output << " ";
  }
}
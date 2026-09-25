#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <pthread.h>
#include <unistd.h>

using namespace std;

struct arguments{ // Thread data
  int prev;
  int curr;
  string output;
};


void* inOrder(void* arg_ptr){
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

  for (int i=0; i<nums.size(); i++){ 
    if (i == 0){
      args[i].prev = -1; //
    }
    else{
      args[i].prev = nums[i-1];
    }
    args[i].curr = 0;  /* What value will go here as an input for the arguments array? 0 IS A PLACE HOLDER*/

    //pthread_create here


  }

  //pthread_join here


  for (int i=0; i<nums.size(); i++){ // output
    cout << args[i].output << endl;
  }
}
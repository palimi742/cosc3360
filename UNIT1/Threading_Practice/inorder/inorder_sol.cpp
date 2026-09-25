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
    struct arguments* args = (struct arguments*)arg_ptr;
    if (args->prev <= args->curr) {
        args->output = "Good number: " + to_string(args->curr);
    } 
    else {
        args->output = "Out of order: " + to_string(args->curr);
    }

    return nullptr;
}

int main(){
  vector <int> nums;
  string strNum;

  cin >> strNum;

  for (int i=0; i<strNum.length(); i++){
    nums.push_back(strNum[i] - '0'); //converts string num to integer this way
    //cause in ASCII its like 53- 48 = 5. so '5' - '0' is 53 - 48 = 0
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
    args[i].curr = nums[i];  /* What value will go here as an input for the arguments array?*/

    //pthread_create here
    if (pthread_create(&tid[i], nullptr, inOrder, &args[i])) {
        fprintf(stderr, "Error creating thread\n");
        return 1;
    }


  }

  //pthread_join here
  for (int i = 0; i<nums.size(); i++) {
    pthread_join(tid[i], nullptr);
  }

  for (int i=0; i<nums.size(); i++){ // output
    cout << args[i].output << endl;
  }
}
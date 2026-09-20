#include <iostream>
#include <string>
#include <vector>
using namespace std;

   vector<char> find_unique_symbols(string &message);
   void calculate_frequency(string &message, vector<char> &uniqueSymbols);
   void raw_format(char &currentChar, unsigned short int &totalOccurences);
   void render(); //going to contain 3 arrays. each with 3 objects. from raw_format, little_endian, big_endian.

int main(){
    string message;
    cout << "Enter message: ";
    cin >> message;

    vector<char> uniqueSymbols = find_unique_symbols(message);
    calculate_frequency(message, uniqueSymbols);

    return 0;
}

vector<char> find_unique_symbols(string &inputMessage){
    /* 1.) let's go char by char
        if it doesn't exist. add to vector
        if it does then don't add. will have to loop the vector each time */
    vector<char> uniqueSymbols;
    for(char currentMessageChar: inputMessage){
        bool isUnique = true;
        for(char currentSymbol : uniqueSymbols){
            if(currentSymbol == currentMessageChar){
                isUnique = false;
                break;
            }
        }
        if(isUnique){
            uniqueSymbols.push_back(currentMessageChar);
        }
    }
    return uniqueSymbols;
}

void calculate_frequency(string &message, vector<char> &uniqueSymbols){
    for(char symbol : uniqueSymbols){
        unsigned short int counter = 0;
        for(char currentMessageChar : message){
            if(currentMessageChar == symbol){
                counter++;
            }
        }
        /* from here we call another function based off its counter
        because we just finished checking every character in the message. and we go to the next symbol
        */
       raw_format(symbol, counter);//pass in the current symbol and total occurences
    }
}

void raw_format(char &currentSymbol, unsigned short int &totalOccurences){
    /* Raw Format is simple
    Base 10. decimal
    Base 2, 16 bits
    going to repeatedly divide the quoteint by 2. if quotient % 2 == 0. then 0 bit.
    if it has remainder of 0. then the bit is not active
    Base 16.*/
//----------------------------------------

    unsigned short int base10 = totalOccurences;

    //output will be 16 bits as well

//put into array for easy rendering at the end. [3] objects. 

}















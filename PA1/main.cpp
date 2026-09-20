#include <iostream>
#include <string>
#include <vector>
#include <cmath>

#include <pthread.h>
using namespace std;


   vector<char> find_unique_symbols(string &message); //finding the unique characters.
   void calculate_frequency(string &message, vector<char> &uniqueSymbols); //finding the frequency of each unique symbol

   //formating
   void format_symbol(char &symbol, unsigned short int &counter);
   void raw_format(char &currentChar, unsigned short int &totalOccurences); //raw formating of base 10, base 2, and base 16
   void byte_ordering_schemes(string &base2);
   //a byte is 8 bits. Big Endian and Small Endian are just byte ordering schemes.

   //helpers
   string decimalToBinary(unsigned short int base10);
   string binaryToHex(string &base2);
   int binaryToDecimal(string base2);

int main(){
    string message;
    cout << "Enter message: ";
    cin >> message;

    vector<char> uniqueSymbols = find_unique_symbols(message);
    calculate_frequency(message, uniqueSymbols);
    return 0;
}

vector<char> find_unique_symbols(string &inputMessage){
/* going character by character. assume its already unique.
since we're assuming its unique. check the vector of unique symbols. 
if found. no longer unique. move on to next character */
    vector<char> uniqueSymbols;
    for(char currentMessageChar : inputMessage){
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
/* lets go character by character of uniqueSymbols array.
keeping count of its appearances in the message.
 */
    for(char symbol : uniqueSymbols){
        unsigned short int counter = 0;
        for(char currentMessageChar : message){
            if(currentMessageChar == symbol){
                counter++;
            }
        }
       /* invoke format_symbol since we just finished counting its total frequency in the message */
       format_symbol(symbol, counter);//pass in the current symbol and total occurences counted
    }
}

void format_symbol(char &symbol, unsigned short int &counter){
    raw_format(symbol, counter);
    
    string base2 = decimalToBinary(counter);
    byte_ordering_schemes(base2);
}

void raw_format(char &currentSymbol, unsigned short int &totalOccurences){
    /* Raw Formatting 
    Base 10 is just decimal.
    Base 2 is 16 bits of 0,1.
    Base 16 is hex. using binary to represent each symbol, 
    0-9 is the same as its base 2, 10-16 uses base 2 but now has a symbol [A-Z] */
//----------------------------------------

//base 10:
    unsigned short int base10 = totalOccurences;
//base 2:
    string base2 = "";
    if(base10 == 0){
        base2 = "0";
    }
    //output will be 16 bits as well
    base2 = decimalToBinary(base10);
    //base 16:
    string base16 = "";
    base16 = binaryToHex(base2);

    cout << "Symbol: " << currentSymbol << endl;
    cout << "Frequency (raw) value: " << base10 << endl;
    cout << "Frequency base 2 (raw) value: " << base2 << endl;
    cout << "Frequency base 16 (raw) value: " << base16 << endl;
}

void byte_ordering_schemes(string &base2){
    string MSB = base2.substr(0, 8); //Most Significant Byte
    string LSB = base2.substr(8, 8); //Least Significant Byte

    string bigEndian = MSB + LSB;
    string littleEndian = LSB + MSB;

    int littleEndian_base10 = binaryToDecimal(littleEndian);
    int bigEndian_base10 = binaryToDecimal(bigEndian);

    string littleEndian_base16 = binaryToHex(littleEndian);
    string bigEndian_base16 = binaryToHex(bigEndian);

    cout << "Frequency Little Endian base 10 value: " << littleEndian_base10 << endl;
    cout << "Frequency Little Endian base 2 value: " << littleEndian << endl;
    cout << "Frequency Little Endian base 16 value: " << littleEndian_base16 << endl;

    cout << "Frequency Big Endian base 10 value: " << bigEndian_base10 << endl;
    cout << "Frequency Big Endian base 2 value: " << bigEndian << endl;
    cout << "Frequency Big Endian base 16 value: " << bigEndian_base16 << endl << endl;
}

//helpers for converting
int binaryToDecimal(string base2){
    int base10 = 0;
    int power = 15;
    for(char bit : base2){ //left to write. so start start at 16 bit. 0-15
        if(bit == '1'){
            base10 += pow(2, power);
        }
        power--;
    }
    return base10;
}

string decimalToBinary(unsigned short int base10){
    string base2 = "";
    for(int i = 0; i <= 15; i++){
        if(base10 % 2 == 1){
            base2 = "1" + base2; //to prevent reversing output
        }
        else{
            base2 = "0" + base2;
        }
        base10 /= 2;//since we check every bit. divide by 2 to check the next bit
    }
    return base2;
}

string binaryToHex(string &base2){
    string base16 = "";
    for(int i = 0; i <= 15; i += 4){
        string hexDigit = base2.substr(i, 4); //grab the hex digit,slice into 4 groups, use a switch statement
        //find its total sum to translate into HEX
        //hexDight = 0000. so 8 , 4 , 2 , 1
        int hexSum = 0;
        if(hexDigit[0] == '1'){
            hexSum += 8; //2^3
        }
        if(hexDigit[1] == '1'){
            hexSum += 4;
        }
        if(hexDigit[2] == '1'){
            hexSum += 2;
        }
        if(hexDigit[3] == '1'){
            hexSum += 1;
        }

        switch(hexSum){
            case 0: base16 += '0'; break;
            case 1: base16 += '1'; break;
            case 2: base16 += '2'; break;
            case 3: base16 += '3'; break;
            case 4: base16 += '4'; break;
            case 5: base16 += '5'; break;
            case 6: base16 += '6'; break;
            case 7: base16 += '7'; break;
            case 8: base16 += '8'; break;
            case 9: base16 += '9'; break;
            case 10: base16 += 'A'; break;
            case 11: base16 += 'B'; break;
            case 12: base16 += 'C'; break;
            case 13: base16 += 'D'; break;
            case 14: base16 += 'E'; break;
            case 15: base16 += 'F'; break;
            default: cout << "Invalid Sum Calculation\n";
        }
    }
    return base16;
}
    
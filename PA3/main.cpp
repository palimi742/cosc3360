#include <iostream>
#include <string>
#include <vector>
#include <cmath>

#include <pthread.h>
using namespace std;

// Multithreading. Thread Info
struct info
{
    string message;
    char symbol;
    // formatting:
    // raw
    unsigned short int base10;
    string base2;
    string base16;
    // endians
    string MSB;
    string LSB;

    string bigEndian;
    string littleEndian;

    int littleEndian_base10;
    int bigEndian_base10;

    string littleEndian_base16;
    string bigEndian_base16;

    pthread_mutex_t *bSem;
    pthread_mutex_t *cSem;
    pthread_cond_t *condition;
    int *counter;
    int threadID;
};

void *threadInstructions(void *arg);

// allow reading one at a time. Not all at once. Using Mutex and Semaphores
// Mutex Exclusion

void *change_ptr(void *void_ptr);
vector<char> find_unique_symbols(string &message); // finding the unique characters.
void calculate_frequency(info *char_ptr);          // finding the frequency of each unique symbol
// formating
void format_symbol(info *char_ptr, unsigned short int &counter);
void raw_format(info *char_ptr, unsigned short int &totalOccurences); // raw formating of base 10, base 2, and base 16
void byte_ordering_schemes(info *char_ptr, string &base2);
// a byte is 8 bits. Big Endian and Small Endian are just byte ordering schemes.
// helpers
string decimalToBinary(unsigned short int base10);
string binaryToHex(string &base2);
int binaryToDecimal(string base2);

int main()
{
    string message;
    cout << "Enter message: ";
    cin >> message;

    vector<char> uniqueSymbols = find_unique_symbols(message);
    const int totalUniqueSymbols = uniqueSymbols.size();

    pthread_t tid[totalUniqueSymbols];
    info thread_info;
    // info thread_info[totalUniqueSymbols]; will become one shared argument 
    // every child will receive the same address of this object
    pthread_mutex_t bSem;
    pthread_mutex_t cSem;

    pthread_mutex_init(&bSem, nullptr);
    pthread_mutex_init(&cSem, nullptr);
    pthread_cond_t condition = PTHREAD_COND_INITIALIZER;
    static int counter = 0;

    thread_info.bSem = &bSem;
    thread_info.cSem = &cSem;
    thread_info.condition = &condition;
    thread_info.counter = &counter;
    thread_info.message = message;
    
    for (int i = 0; i < totalUniqueSymbols; i++)
    {
        pthread_t currentThread;
        pthread_mutex_lock(&bSem);
        thread_info.symbol = uniqueSymbols[i];
        thread_info.threadID = i;

        if (pthread_create(&currentThread, NULL, threadInstructions, &thread_info))
        {
            cout << "Error creating thread." << endl;
            return -1;
        }
        tid[i] = currentThread;
    }

    for(int i = 0; i < totalUniqueSymbols; i++){
        pthread_join(tid[i], NULL);
    }

    // removed the previous printing loop statement from PA1
    return 0;
}

void *threadInstructions(void *arg)
{
    info threadArg = *(info *)arg;
    string localMessage = threadArg.message;
    int localID = threadArg.threadID;
    // Want local copies to work with them and so our thread can switch childs.
    // We do this to be able unlock our mutex and use thes
    pthread_mutex_unlock(threadArg.bSem);
    // Start calling functions
    calculate_frequency(&threadArg);

    // To not print out of order
    pthread_mutex_lock(threadArg.cSem);
    while (*threadArg.counter != localID)
    {
        pthread_cond_wait(threadArg.condition, threadArg.cSem);
    }
    pthread_mutex_unlock(threadArg.cSem);
    // Output
    cout << "Symbol: " << threadArg.symbol << endl;
    cout << "Frequency (raw) value: " << threadArg.base10 << endl;
    cout << "Frequency base 2 (raw) value: " << threadArg.base2 << endl;
    cout << "Frequency base 16 (raw) value: " << threadArg.base16 << endl;

    cout << "Frequency Little Endian base 10 value: " << threadArg.littleEndian_base10 << endl;
    cout << "Frequency Little Endian base 2 value: " << threadArg.littleEndian << endl;
    cout << "Frequency Little Endian base 16 value: " << threadArg.littleEndian_base16 << endl;

    cout << "Frequency Big Endian base 10 value: " << threadArg.bigEndian_base10 << endl;
    cout << "Frequency Big Endian base 2 value: " << threadArg.bigEndian << endl;
    cout << "Frequency Big Endian base 16 value: " << threadArg.bigEndian_base16 << endl << endl;

    pthread_mutex_lock(threadArg.cSem);
    (*threadArg.counter)++;
    pthread_cond_broadcast(threadArg.condition);
    pthread_mutex_unlock(threadArg.cSem);
    return NULL;
}

vector<char> find_unique_symbols(string &inputMessage)
{
    /* going character by character. assume its already unique.
    since we're assuming its unique. check the vector of unique symbols.
    if found. no longer unique. move on to next character */
    vector<char> uniqueSymbols;
    for (char currentMessageChar : inputMessage)
    {
        bool isUnique = true;
        for (char currentSymbol : uniqueSymbols)
        {
            if (currentSymbol == currentMessageChar)
            {
                isUnique = false;
                break;
            }
        }
        if (isUnique)
        {
            uniqueSymbols.push_back(currentMessageChar);
        }
    }
    return uniqueSymbols;
}

void *change_ptr(void *void_ptr)
{
    info *char_ptr = (info *)void_ptr;
    // from here we can start calling functions.  with calculate frequency first
    calculate_frequency(char_ptr);
    return NULL;
}

void calculate_frequency(info *char_ptr)
{
    // since the parameter is a pointer. pass in a memory address of the same data type

    /* lets go character by character in the message. if any character matches our symbol.
    increament counter to keep track.
     */
    unsigned short int counter = 0; // move counter out the loop. since each thread is independent
    for (char currentCharOfMessage : char_ptr->message)
    {
        if (currentCharOfMessage == char_ptr->symbol)
        {
            counter++;
        }
    }
    /* invoke format_symbol since we just finished counting its total frequency in the message */
    format_symbol(char_ptr, counter); // pass in the current symbol and total occurences counted
}

void format_symbol(info *char_ptr, unsigned short int &counter)
{
    raw_format(char_ptr, counter);

    string base2 = decimalToBinary(counter);
    byte_ordering_schemes(char_ptr, base2);
}

void raw_format(info *char_ptr, unsigned short int &totalOccurences)
{
    /* Raw Formatting
    Base 10 is just decimal.
    Base 2 is 16 bits of 0,1.
    Base 16 is hex. using binary to represent each symbol,
    0-9 is the same as its base 2, 10-16 uses base 2 but now has a symbol [A-Z] */
    //----------------------------------------

    // base 10:
    char_ptr->base10 = totalOccurences;
    // base 2:
    // output will be 16 bits as well
    char_ptr->base2 = "";
    char_ptr->base2 = decimalToBinary(char_ptr->base10);
    // base 16:
    // 4 digts each holding 4 bit
    char_ptr->base16 = "";
    char_ptr->base16 = binaryToHex(char_ptr->base2);

    // cout << "Symbol: " << char_ptr->symbol << endl;
    // cout << "Frequency (raw) value: " << char_ptr->base10 << endl;
    // cout << "Frequency base 2 (raw) value: " << char_ptr->base2 << endl;
    // cout << "Frequency base 16 (raw) value: " << char_ptr->base16 << endl;
}

void byte_ordering_schemes(info *char_ptr, string &base2)
{
    // substring does (index start, length)
    char_ptr->MSB = base2.substr(0, 8); // Most Significant Byte
    char_ptr->LSB = base2.substr(8, 8); // Least Significant Byte

    char_ptr->bigEndian = char_ptr->MSB + char_ptr->LSB;
    char_ptr->littleEndian = char_ptr->LSB + char_ptr->MSB;

    char_ptr->littleEndian_base10 = binaryToDecimal(char_ptr->littleEndian);
    char_ptr->bigEndian_base10 = binaryToDecimal(char_ptr->bigEndian);

    char_ptr->littleEndian_base16 = binaryToHex(char_ptr->littleEndian);
    char_ptr->bigEndian_base16 = binaryToHex(char_ptr->bigEndian);

    // cout << "Frequency Little Endian base 10 value: " << char_ptr->littleEndian_base10 << endl;
    // cout << "Frequency Little Endian base 2 value: " << char_ptr->littleEndian << endl;
    // cout << "Frequency Little Endian base 16 value: " << char_ptr->littleEndian_base16 << endl;

    // cout << "Frequency Big Endian base 10 value: " << char_ptr->bigEndian_base10 << endl;
    // cout << "Frequency Big Endian base 2 value: " << char_ptr->bigEndian << endl;
    // cout << "Frequency Big Endian base 16 value: " << char_ptr->bigEndian_base16 << endl << endl;
}
// helpers for converting
int binaryToDecimal(string base2)
{
    int base10 = 0;
    int power = 15;
    for (char bit : base2)
    { // left to write. so start start at 16 bit. 0-15
        if (bit == '1')
        {
            base10 += pow(2, power);
        }
        power--;
    }
    return base10;
}

string decimalToBinary(unsigned short int base10)
{
    string base2 = "";
    for (int i = 0; i <= 15; i++)
    {
        if (base10 % 2 == 1)
        {
            base2 = "1" + base2; // to prevent reversing output
        }
        else
        {
            base2 = "0" + base2;
        }
        base10 /= 2; // since we check every bit. divide by 2 to check the next bit
    }
    return base2;
}

string binaryToHex(string &base2)
{
    string base16 = "";
    for (int i = 0; i <= 15; i += 4)
    {
        string hexDigit = base2.substr(i, 4); // grab the hex digit,slice into 4 groups, use a switch statement
        // find its total sum to translate into HEX
        // hexDight = 0000. so 8 , 4 , 2 , 1
        int hexSum = 0;
        if (hexDigit[0] == '1')
        {
            hexSum += 8; // 2^3
        }
        if (hexDigit[1] == '1')
        {
            hexSum += 4;
        }
        if (hexDigit[2] == '1')
        {
            hexSum += 2;
        }
        if (hexDigit[3] == '1')
        {
            hexSum += 1;
        }

        switch (hexSum)
        {
        case 0:
            base16 += '0';
            break;
        case 1:
            base16 += '1';
            break;
        case 2:
            base16 += '2';
            break;
        case 3:
            base16 += '3';
            break;
        case 4:
            base16 += '4';
            break;
        case 5:
            base16 += '5';
            break;
        case 6:
            base16 += '6';
            break;
        case 7:
            base16 += '7';
            break;
        case 8:
            base16 += '8';
            break;
        case 9:
            base16 += '9';
            break;
        case 10:
            base16 += 'A';
            break;
        case 11:
            base16 += 'B';
            break;
        case 12:
            base16 += 'C';
            break;
        case 13:
            base16 += 'D';
            break;
        case 14:
            base16 += 'E';
            break;
        case 15:
            base16 += 'F';
            break;
        default:
            cout << "Invalid Sum Calculation\n";
        }
    }
    return base16;
}

// This is all from PA1 we build from this
// 2 mutex semaphores
// Trying to output before we join the threads
// So I belive we should be use the thread struct just once

/* Print Statement from PA1.
cout << thread_info[i].symbol << endl;
cout << "Frequency (raw) value: " << thread_info[i].base10 << endl;
cout << "Frequency base 2 (raw) value: " << thread_info[i].base2 << endl;
cout << "Frequency base 16 (raw) value: " << thread_info[i].base16 << endl;

cout << "Frequency Little Endian base 10 value: " << thread_info[i].littleEndian_base10 << endl;
cout << "Frequency Little Endian base 2 value: " << thread_info[i].littleEndian << endl;
cout << "Frequency Little Endian base 16 value: " << thread_info[i].littleEndian_base16 << endl;

cout << "Frequency Big Endian base 10 value: " << thread_info[i].bigEndian_base10 << endl;
cout << "Frequency Big Endian base 2 value: " << thread_info[i].bigEndian << endl;
cout << "Frequency Big Endian base 16 value: " << thread_info[i].bigEndian_base16 << endl << endl;

*/
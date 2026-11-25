// Write your code here
// Hostname = 172.25.170.223, port = 3360

//
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <iostream>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#include <string>
#include <vector>
#include <cmath>

#include <pthread.h>
using namespace std;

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
};

void calculate_frequency(info *char_ptr); // finding the frequency of each unique symbol

// formating
void format_symbol(info *char_ptr, unsigned short int &counter);
void raw_format(info *char_ptr, unsigned short int &totalOccurences); // raw formating of base 10, base 2, and base 16
void byte_ordering_schemes(info *char_ptr, string &base2);
// a byte is 8 bits. Big Endian and Small Endian are just byte ordering schemes.

// helpers
string decimalToBinary(unsigned short int base10);
string binaryToHex(string &base2);
int binaryToDecimal(string base2);

// Fireman function
void fireman(int)
{
    while (waitpid(-1, NULL, WNOHANG) > 0)
        ;
}

int main(int argc, char *argv[])
{
    int sockfd, newsockfd, portno, clilen;
    struct sockaddr_in serv_addr, cli_addr;
    int n, msgSize = 0;

    // Creating a signal to execute the fireman function when a child process end its execution
    signal(SIGCHLD, fireman);

    // Check for the port number from the command line
    if (argc < 2)
    {
        std::cerr << "ERROR, no port provided\n";
        exit(1);
    }

    // Create a socket descriptor
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
    {
        std::cerr << "ERROR opening socket";
        exit(1);
    }

    // Populate the sockaddr_in structure
    bzero((char *)&serv_addr, sizeof(serv_addr));
    portno = atoi(argv[1]);
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    // Bind the socket descriptor with the sockaddr_in structure
    if (::bind(sockfd, (struct sockaddr *)&serv_addr,
               sizeof(serv_addr)) < 0)
    {
        std::cerr << "ERROR on binding";
        exit(1);
    }

    // Set the maximum number of concurrent connections
    listen(sockfd, 20);
    clilen = sizeof(cli_addr);
    while (true)
    {
        // Accept a request from the client. A new socket descriptor is created to handle the request
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, (socklen_t *)&clilen);

        // Create a child process to answer the request.
        if (fork() == 0)
        {
            if (newsockfd < 0)
            {
                std::cerr << "ERROR on accept";
                exit(1);
            }
            // reading the unique symbol
            char symbol;
            n = read(newsockfd, &symbol, sizeof(char));
            if (n < 0)
            {
                cerr << "ERROR reading from socket";
                exit(1);
            }

            // reading the length of text
            n = read(newsockfd, &msgSize, sizeof(int));
            if (n < 0)
            {
                std::cerr << "ERROR reading from socket";
                exit(1);
            }

            // reading the actual text
            char *messageBuffer = new char[msgSize + 1];
            bzero(messageBuffer, msgSize + 1);
            n = read(newsockfd, messageBuffer, msgSize);
            if (n < 0)
            {
                cerr << "ERROR reading from socket" << endl;
                exit(1);
            }

            string buffer = messageBuffer; // copies
            delete[] messageBuffer;        // free up space

            info dataFromClient;
            dataFromClient.symbol = symbol;
            dataFromClient.message = buffer;

            calculate_frequency(&dataFromClient);

            // start of 9 sending data of all our results
            // raw, int
            n = write(newsockfd, &dataFromClient.base10, sizeof(dataFromClient.base10));
            if (n < 0)
            {
                cerr << "ERROR writting to socket" << endl;
                exit(1);
            }
            // string
            int base2Size = dataFromClient.base2.size();
            n = write(newsockfd, &base2Size, sizeof(int));
            if (n < 0)
            {
                cerr << "ERROR writting to socket" << endl;
                exit(1);
            }
            n = write(newsockfd, dataFromClient.base2.c_str(), base2Size);
            if (n < 0)
            {
                cerr << "ERROR writting to socket";
                exit(1);
            }

            int base16Size = dataFromClient.base16.size();
            n = write(newsockfd, &base16Size, sizeof(int));
            if (n < 0)
            {
                cerr << "ERROR writting to socket" << endl;
                exit(1);
            }
            n = write(newsockfd, dataFromClient.base16.c_str(), base16Size);
            if (n < 0)
            {
                cerr << "ERROR writting to socket";
                exit(1);
            }

            // little endian, int
            n = write(newsockfd, &dataFromClient.littleEndian_base10, sizeof(dataFromClient.littleEndian_base10));
            if (n < 0)
            {
                cerr << "ERROR writting to socket" << endl;
                exit(1);
            }
            // string
            int littleEndianSize = dataFromClient.littleEndian.size();
            n = write(newsockfd, &littleEndianSize, sizeof(int));
            if (n < 0)
            {
                cerr << "ERROR writting to socket" << endl;
                exit(1);
            }
            n = write(newsockfd, dataFromClient.littleEndian.c_str(), littleEndianSize);
            if (n < 0)
            {
                cerr << "ERROR writting to socket";
                exit(1);
            }

            int littleEndianBase16Size = dataFromClient.littleEndian_base16.size();
            n = write(newsockfd, &littleEndianBase16Size, sizeof(int));
            if (n < 0)
            {
                cerr << "ERROR writting to socket" << endl;
                exit(1);
            }
            n = write(newsockfd, dataFromClient.littleEndian_base16.c_str(), littleEndianBase16Size);
            if (n < 0)
            {
                cerr << "ERROR writting to socket";
                exit(1);
            }

            // big endian, int
            n = write(newsockfd, &dataFromClient.bigEndian_base10, sizeof(dataFromClient.bigEndian_base10));
            if (n < 0)
            {
                cerr << "ERROR writting to socket" << endl;
                exit(1);
            }
            // string
            int bigEndianSize = dataFromClient.bigEndian.size();
            n = write(newsockfd, &bigEndianSize, sizeof(int));
            if (n < 0)
            {
                cerr << "ERROR writting to socket" << endl;
                exit(1);
            }
            n = write(newsockfd, dataFromClient.bigEndian.c_str(), bigEndianSize);
            if (n < 0)
            {
                cerr << "ERROR writting to socket";
                exit(1);
            }

            int bigEndianBase16Size = dataFromClient.bigEndian_base16.size();
            n = write(newsockfd, &bigEndianBase16Size, sizeof(int));
            if (n < 0)
            {
                cerr << "ERROR writting to socket" << endl;
                exit(1);
            }
            n = write(newsockfd, dataFromClient.bigEndian_base16.c_str(), bigEndianBase16Size);
            if (n < 0)
            {
                cerr << "ERROR writting to socket";
                exit(1);
            }

            // Close the newsocket descriptor
            close(newsockfd);

            // Terminate the child process
            _exit(0);
        }
    }
    close(sockfd);
    return 0;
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

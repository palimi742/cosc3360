// Write your code here
#include <unistd.h>
#include <iostream>
#include <string.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#include <string>
#include <vector>
#include <cmath>

#include <pthread.h>
using namespace std;

// Multithreading. Thread Info.
// Going to be using Multithreading in the client.
struct info
{
    char *serverHostName;
    char *portno;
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

vector<char> find_unique_symbols(string &message); // finding the unique characters.
void *change_ptr(void *void_ptr);

int main(int argc, char *argv[])
{
    int portno;

    string message;
    getline(cin, message);
    vector<char> uniqueSymbols = find_unique_symbols(message);
    const int totalUniqueSymbols = uniqueSymbols.size();
    pthread_t tid[totalUniqueSymbols];
    info thread_info[totalUniqueSymbols];

    // Checking for the hostname and port number from the command line.
    if (argc < 3)
    {
        std::cerr << "usage " << argv[0] << "hostname port\n";
        exit(0);
    }

    for (int i = 0; i < totalUniqueSymbols; i++)
    {

        thread_info[i].message = message;
        thread_info[i].symbol = uniqueSymbols[i];

        thread_info[i].portno = argv[2];
        thread_info[i].serverHostName = argv[1];

        if (pthread_create(&tid[i], NULL, change_ptr, (void *)&thread_info[i]))
        {
            cout << "Error creating thread\n";
            return 1;
        }
    }

    for (int i = 0; i < totalUniqueSymbols; i++)
    {
        pthread_join(tid[i], NULL);
    }

    for (int i = 0; i < totalUniqueSymbols; i++)
    {
        cout << "Symbol: " << thread_info[i].symbol << endl;
        cout << "Frequency (raw) value: " << thread_info[i].base10 << endl;
        cout << "Frequency base 2 (raw) value: " << thread_info[i].base2 << endl;
        cout << "Frequency base 16 (raw) value: " << thread_info[i].base16 << endl;

        cout << "Frequency Little Endian base 10 value: " << thread_info[i].littleEndian_base10 << endl;
        cout << "Frequency Little Endian base 2 value: " << thread_info[i].littleEndian << endl;
        cout << "Frequency Little Endian base 16 value: " << thread_info[i].littleEndian_base16 << endl;

        cout << "Frequency Big Endian base 10 value: " << thread_info[i].bigEndian_base10 << endl;
        cout << "Frequency Big Endian base 2 value: " << thread_info[i].bigEndian << endl;
        cout << "Frequency Big Endian base 16 value: " << thread_info[i].bigEndian_base16 << endl
             << endl;
    }

    return 0;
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

    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    struct hostent *server;

    // Creating a socket descriptor
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
        std::cerr << "ERROR opening socket";

    // Storing the hostname information
    server = gethostbyname(char_ptr->serverHostName);
    if (server == NULL)
    {
        std::cerr << "ERROR, no such host\n";
        exit(0);
    }

    // Transforming the port number to int
    portno = atoi(char_ptr->portno);

    // Populating the sockaddr_in structure
    bzero((char *)&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    bcopy((char *)server->h_addr,
          (char *)&serv_addr.sin_addr.s_addr,
          server->h_length);
    serv_addr.sin_port = htons(portno);

    // Connecting to the server
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
    {
        std::cerr << "ERROR connecting";
        exit(1);
    }

    // Sending a symbol
    // ### send a symbol. our char
    n = write(sockfd, &char_ptr->symbol, sizeof(char));
    if (n < 0)
    {
        std::cerr << "ERROR writing to socket";
        exit(1);
    }

    // sending message length
    int msgSize = char_ptr->message.size();
    n = write(sockfd, &msgSize, sizeof(int));
    if (n < 0)
    {
        cerr << "ERROR writing to socket";
        exit(1);
    }

    // sending whole message
    n = write(sockfd, char_ptr->message.c_str(), msgSize);
    if (n < 0)
    {
        cerr << "ERROR writing to socket";
        exit(1);
    }

    // reading data results sent from computations in server.cpp
    // raw
    n = read(sockfd, &char_ptr->base10, sizeof(char_ptr->base10));
    if (n < 0)
    {
        cerr << "ERROR reading from socket";
        exit(1);
    }
    int base2Size;
    n = read(sockfd, &base2Size, sizeof(int));
    if (n < 0)
    {
        cerr << "ERROR reading from socket";
        exit(1);
    }
    char *base2Buffer = new char[base2Size + 1]();
    n = read(sockfd, base2Buffer, base2Size);
    if (n < 0)
    {
        cerr << "ERROR reading from socket";
        delete[] base2Buffer;
        exit(1);
    }
    char_ptr->base2 = base2Buffer;
    delete[] base2Buffer;

    int base16Size;
    n = read(sockfd, &base16Size, sizeof(int));
    if (n < 0)
    {
        cerr << "ERROR reading socket";
        exit(1);
    }
    char *base16Buffer = new char[base16Size + 1]();
    n = read(sockfd, base16Buffer, base16Size);
    if (n < 0)
    {
        cerr << "ERROR reading socket";
        delete[] base16Buffer;
        exit(1);
    }
    char_ptr->base16 = base16Buffer;
    delete[] base16Buffer;

    // little endian
    n = read(sockfd, &char_ptr->littleEndian_base10, sizeof(char_ptr->littleEndian_base10));
    if (n < 0)
    {
        cerr << "ERROR reading from socket";
        exit(1);
    }
    int littleEndianSize;
    n = read(sockfd, &littleEndianSize, sizeof(int));
    if (n < 0)
    {
        cerr << "ERROR reading socket";
        exit(1);
    }
    char *littleEndianBuffer = new char[littleEndianSize + 1]();
    n = read(sockfd, littleEndianBuffer, littleEndianSize);
    if (n < 0)
    {
        cerr << "ERROR reading from socket";
        delete[] littleEndianBuffer;
        exit(1);
    }
    char_ptr->littleEndian = littleEndianBuffer;
    delete[] littleEndianBuffer;

    int littleEndianBase16Size;
    n = read(sockfd, &littleEndianBase16Size, sizeof(int));
    if (n < 0){
        cerr << "ERROR reading from socket";
        exit(1);
    }
    char *littleEndianBase16Buffer = new char[littleEndianBase16Size + 1]();
    n = read(sockfd, littleEndianBase16Buffer, littleEndianBase16Size);
    if(n < 0){
        cerr << "ERROR reading socket";
        exit(1);
    }
    char_ptr->littleEndian_base16 = littleEndianBase16Buffer;
    delete[] littleEndianBase16Buffer;

    // big endian
    n = read(sockfd, &char_ptr->bigEndian_base10, sizeof(char_ptr->bigEndian_base10));
    if (n < 0)
    {
        cerr << "ERROR reading from socket";
        exit(1);
    }

    int bigEndianSize;
    n = read(sockfd, &bigEndianSize, sizeof(int));
    if(n < 0){
        cout << "ERROR reading from socket";
        exit(1);
    }
    char *bigEndianBuffer = new char[bigEndianSize + 1]();
    n = read(sockfd, bigEndianBuffer, bigEndianSize);
    if(n < 0){
        cout << "ERROR reading from socket";
        delete[] bigEndianBuffer;
        exit(1);
    }
    char_ptr->bigEndian = bigEndianBuffer;
    delete[] bigEndianBuffer;

    int bigEndianBase16Size;
    n = read(sockfd, &bigEndianBase16Size, sizeof(int));
    if(n < 0){
        cerr << "ERROR reading from socket";
        exit(1);
    }
    char *bigEndianBase16Buffer = new char[bigEndianBase16Size + 1]();
    n = read(sockfd, bigEndianBase16Buffer, bigEndianBase16Size);
    if (n < 0){
        cerr << "ERROR reading from socket";
        delete[] bigEndianBase16Buffer;
        exit(1);
    }
    char_ptr->bigEndian_base16 = bigEndianBase16Buffer;
    delete[] bigEndianBase16Buffer;

    // Closing the socket
    close(sockfd);

    return NULL;
}
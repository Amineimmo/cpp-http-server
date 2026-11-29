#pragma once

#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>

class Server{
    private:
    std::string _adress;
    unsigned short port;
    int listenSocket_;
    bool checkIP();
    bool checkport();

    public:
    Server(std::string adress,unsigned short port)
}
#pragma once

#include <string>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>


class Server{
    private:
    std::string _adress;
    unsigned short _port;
    int listenSocket_ = -1;
    public:
    Server(std::string adress,unsigned short port);
    void start();
    void run();
    void handleClient(int s);
};
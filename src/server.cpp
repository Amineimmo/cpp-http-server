#include "../include/server.hpp"
#include <iostream>
#include <string>
#include <cstring>
#include "../include/HttpRequest.hpp"

Server::Server(std::string adress,unsigned short port){
    _adress = adress;
    _port = port;
}
bool Server::start(){
      listenSocket_ = ::socket(AF_INET,SOCK_STREAM,0);
    if(listenSocket_ < 0){
        perror("socket");
        return false;
    }
        sockaddr_in service{};
        service.sin_family = AF_INET;
        service.sin_port = htons(_port);
        if (inet_pton(AF_INET, _adress.c_str(), &service.sin_addr) != 1) {
        std::cerr << "Invalid IPv4 address\n";
        return false;
    }
    if (::bind(listenSocket_, reinterpret_cast<sockaddr*>(&service),
               sizeof(service)) < 0) {
        perror("bind");
        return false;
    }

    if (::listen(listenSocket_, SOMAXCONN) < 0) {
        perror("listen");
        return false;
    }
    return true;
}
void Server::handleClient(int s){
    char buffer[4096];
    std::string raw;
    ssize_t bytes_read = read(s,buffer,4096);
    if(bytes_read > 0){
        buffer[bytes_read] = '\0';
        raw.append(buffer,bytes_read);
        HTTPrequest r;
        HTTPresponse res;
        if(!Parsingreq(raw,r)){
            res.status_code = 400;
            res.status_text = "Bad Request";
            res.body = "Bad Request";
            res.headers["Content-Type"] = "text/plain";
            res.headers["Content-Length"] = std::to_string(res.body.size());
            return;
        }
        std::cout << r.body << std::endl;
        res = handlerequest(r);
        std::string message = toString(res);
        send(s, message.c_str(), message.size(), MSG_NOSIGNAL);
    } else if(bytes_read == 0){
        std::cout << "Peer disconnected \n";
        return;
    } else {
        perror("read");
    }

}
void Server::run(){
    while(true){
        std::cout<<"Server ON!"<<std::endl;
        int clientsocket = accept(listenSocket_,NULL,NULL);
        if(clientsocket < 0 ){
            perror("failed to accept");
        }else{
            std::cout << "Client connected ! " << std::endl;
            handleClient(clientsocket);
        }
        close(clientsocket);
    }
}


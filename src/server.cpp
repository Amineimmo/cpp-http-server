#include "../include/server.hpp"


Server::Server(std::string adress,unsigned short prt){
    _adress = adress;
    port = prt;
}
void Server::start(){
      listenSocket_ = ::socket(AF_INET,SOCK_STREAM,0);
    if(listenSocket_ < -1){
        std::cerr<<"Error creating a socket ! "<< perror() << std::endl;
        return;
    }
        sockaddr_in service{};
        service?sin_family = AF_INET;
        service.sin_port = htons(port);
        if (inet_pton(AF_INET, address_.c_str(), &service.sin_addr) != 1) {
        std::cerr << "Invalid IPv4 address\n";
        return;
    }
    if (::bind(listenSocket_, reinterpret_cast<sockaddr*>(&service),
               sizeof(service)) < 0) {
        perror("bind");
        return;
    }

    if (::listen(listenSocket_, SOMAXCONN) < 0) {
        perror("listen");
        return;
    }
}
void Server::run(){
    while(true){
        std::cout<<"Server ON!"<<std::endl;
        int clientsocket = accept(listenSocket_,NULL,NULL);
        if(clientsocket < 0 ){
            std::cout << "failed to accept " << perror() << std::endl;
        }else{
            std::cout << "Client connected ! " << std::endl;
        }
    }
}
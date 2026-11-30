#include "../include/server.hpp"
#include <iostream>
#include <string>
#include <cstring>
#include "../include/HttpRequest.hpp"
#include <random>
#include <fstream>
#include <cstdio>

//for random uuids
std::string uuid() {
    static std::mt19937 gen(std::random_device{}());
    unsigned char b[16];
    for (auto& x : b) x = gen() & 0xFF;
    b[6] = (b[6] & 0x0F) | 0x40;
    b[8] = (b[8] & 0x3F) | 0x80;
    char out[37];
    snprintf(out, sizeof(out),
        "%02x%02x%02x%02x-%02x%02x-%02x%02x-%02x%02x-%02x%02x%02x%02x%02x%02x",
        b[0], b[1], b[2],  b[3], b[4], b[5],
        b[6], b[7], b[8],  b[9],
        b[10], b[11], b[12], b[13], b[14], b[15]);
    return out;
}

const size_t MAX_HEADER_SIZE = 8 * 1024; 


std::string getIMGbytes(std::string body){
    std::string actual_image;
    size_t ctnt_type = body.find("Content-Type: ");
    size_t eof = body.find("\r\n",ctnt_type);
    ctnt_type+=14;
    std::string type_image = body.substr(ctnt_type,eof-ctnt_type);
    std::transform(type_image.begin(), type_image.end(), type_image.begin(),
    [](unsigned char c){ return std::tolower(c); });
    size_t bef_indx;
    size_t type = type_image.find("png");
    if(type == std::string::npos){
        type = type_image.find("jpeg");
        if(type == std::string::npos){
            return "";
        }else{
             bef_indx = body.find("\xFF\xD8\xFF");
             if (bef_indx == std::string::npos) return "";
        }
    } else {
        bef_indx = body.find("\x89PNG");
        if (bef_indx == std::string::npos) return "";
    }
    size_t last_indx = body.find("\r\n--",bef_indx);
    actual_image = body.substr(bef_indx,last_indx-bef_indx);
    return actual_image;
}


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
    auto sendError = [&](int code, const std::string& text) {
        HTTPresponse err;
        err.status_code = code;
        err.status_text = text;
        err.body = text;
        err.headers["Content-Type"] = "text/plain";
        err.headers["Content-Length"] = std::to_string(err.body.size());
        std::string message = toString(err);
        send(s, message.c_str(), message.size(), MSG_NOSIGNAL);
    };

    char buffer[4096];
    std::string raw;

    while (raw.find("\r\n\r\n") == std::string::npos) {
        if (raw.size() > MAX_HEADER_SIZE) {
            sendError(431, "Request Header Fields Too Large");
            return;
        }
        ssize_t bytes_read = read(s, buffer, sizeof(buffer));
        if (bytes_read == 0) {
            std::cout << "Peer disconnected \n";
            return;
        }
        if (bytes_read < 0) {
            perror("read");
            return;
        }
        raw.append(buffer, bytes_read);
    }

    size_t pos = raw.find("\r\n\r\n");
    size_t bodyStart = pos + 4;
    size_t ln = 0;
    size_t head = raw.find("Content-Length");
    if(head == std::string::npos){
        head = raw.find("content-length");
        if(head == std::string::npos){
            head = raw.find("CONTENT-LENGTH");
        }
    }
    if (head != std::string::npos && head < pos) {
        size_t colon = raw.find(':', head);
        size_t eol = raw.find("\r\n", head);
        if (colon == std::string::npos || colon > eol) {
            sendError(400, "Bad Request");
            return;
        }
        size_t xo = colon + 1;
        while (xo < eol && raw[xo] == ' ') xo++;
        std::string sze = raw.substr(xo, eol - xo);
        if (sze.empty() || sze.size() > 8 ||
            !std::all_of(sze.begin(), sze.end(),
                         [](unsigned char c) { return std::isdigit(c); })) {
            sendError(400, "Bad Request");
            return;
        }
        ln = std::stoul(sze);
        if (ln > MAX_BODY_SIZE) {
            sendError(413, "Payload Too Large");
            return;
        }
    }

    while (raw.size() < bodyStart + ln) {
        ssize_t n = read(s, buffer, sizeof(buffer));
        if (n == 0) {
            std::cout << "Peer disconnected \n";
            return;
        }
        if (n < 0) {
            perror("read");
            return;
        }
        raw.append(buffer, n);
    }

    HTTPrequest r;
    if (!Parsingreq(raw, r)) {
        sendError(400, "Bad Request");
        return;
    }
    if(r.method == "POST" && r.path == "/hakimage"){
        std::string img_data = getIMGbytes(r.body);
        std::fstream fs;
        fs.open("tests/receivedImages/received"+uuid()+".png", std::ios::out | std::ios::binary | std::ios::trunc);
        if(!fs.is_open()){
            std::cerr<<"Couldnt open the file\n";
        }else{
        fs.write(img_data.data(), img_data.size());
        fs.close();
        }
    }
    HTTPresponse res = handlerequest(r);
    std::string message = toString(res);
    send(s, message.c_str(), message.size(), MSG_NOSIGNAL);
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



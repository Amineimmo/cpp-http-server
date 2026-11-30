#include <string>
#include <map>

struct HTTPrequest {
    std::string method;
    std::string path;
    std::string version;
    std::map<std::string,std::string> headers;
    std::string body;
};

std::string handlerequest(HTTPrequest& req){
    if(req.method == "GET" && req.path == "/"){
        return "Heyy";
    }
    if(req.method == "POST" && req.path == "/"){
        std::cout << "Client said : " << req.body << "/n";
        return "Message received";
    }
    return "Invalid";
}

HTTPrequest Parsingreq(std::string s){
    HTTPrequest req;
    //getting the request line
    int i = 0;
    //method
    while(s[i] != ' '){ 
        req.method += s[i];
        i++;
    }
    i++;
    //path
    while(s[i] != ' '){ 
        req.path += s[i];
        i++;
    }
    i++;
    //version
    while(s[i] != '\r'){ 
        req.version += s[i];
        i++;
    }
    i+=2;
    while(true){
        std::string type;
    std::string content;
    while(s[i] != ':'){ 
        type += s[i];
        i++;
    }
    i++;
    while(s[i] != '\r'){ 
        content += s[i];
        i++;
    }
    i+=2;
    req.headers[type] = content;
    type = "";
    content = "";
    if(s[i] == '\r' && s[i+1] =='\n'){
        break;
    }
    }
    i+=2;
    while(s[i] != '\0'){ 
        req.body += s[i];
        i++;
    }
    return req;
}
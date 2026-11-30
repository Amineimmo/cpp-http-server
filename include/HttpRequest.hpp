#include <string>
#include <map>
#include "HttpResponse.hpp"

struct HTTPrequest {
    std::string method;
    std::string path;
    std::string version;
    std::map<std::string,std::string> headers;
    std::string body;
};

HTTPresponse handlerequest(const HTTPrequest& req){
    HTTPresponse res;

    if(req.method == "GET" && req.path == "/"){
         res.body = "The ressource you want is unavailable now !";
    } else
    if(req.method == "POST" && req.path == "/"){
        res.body = "Message received, connection khdama";
    } else if(req.method == "HEAD" && req.path == "/"){
        res.body = "";
    }
    else{
        res.status_code = 404;
        res.status_text = "Not Found";
        res.body = "Not found";
    }
    res.headers["Content-Type"] = "text/plain";
    res.headers["Content-Length"] = std::to_string(res.body.size());
    res.headers["Access-Control-Allow-Origin"] = "*";
    return res;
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
    //headers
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
    //body
    while(s[i] != '\0'){ 
        req.body += s[i];
        i++;
    }
    return req;
}


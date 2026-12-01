#include <string>
#include <map>
#include "HttpResponse.hpp"
#include <cctype>
#include <algorithm>
#include <fstream>
#include <sstream>

struct HTTPrequest {
    std::string method;
    std::string path;
    std::string version;
    std::map<std::string,std::string> headers;
    std::string body;
};

const size_t MAX_BODY_SIZE = 1024 * 1024;

std::string readfiletostring(const std::string& filepath){
    std::ifstream file(filepath, std::ios::in);
     if (!file.is_open()) {
        std::cerr << "Failed to open " << filepath << std::endl;
        return "";
    }
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}
HTTPresponse handlerequest(const HTTPrequest& req){
    HTTPresponse res;
    if((req.method == "GET" || req.method == "HEAD") && req.path == "/script.js"){
         res.body = readfiletostring("tests/script.js");
    }
    else if((req.method == "GET" || req.method == "HEAD") && req.path == "/style.css"){
         res.body = readfiletostring("tests/style.css");
    }
    else if((req.method == "GET" || req.method == "HEAD") && req.path == "/index.html"){
         res.body = readfiletostring("tests/index.html");
    }
     else if(req.method == "POST" && req.path == "/hakimage"){
        res.body = "Image received";
    }
    else if(req.method == "POST" && req.path == "/"){
        res.body = "Message received, connection khdama";
    }
    else{
        res.status_code = 404;
        res.status_text = "Not Found";
        res.body = "Not found";
    }
    res.headers["Content-Type"] = "text/plain";
    if (req.path == "/script.js") res.headers["Content-Type"] = "application/javascript";
    if (req.path == "/index.html") res.headers["Content-Type"] = "text/html";
    if (req.path == "/style.css") res.headers["Content-Type"] = "text/css";
    res.headers["Content-Length"] = std::to_string(res.body.size());
    if (req.method == "HEAD") res.body.clear();
    res.headers["Access-Control-Allow-Origin"] = "*";
    return res;
}

bool Parsingreq(std::string s,HTTPrequest& req){
    //request line
   size_t linend = s.find("\r\n");
   if(linend == std::string::npos) return false;

   size_t sp1 = s.find(' ');
   if(sp1 == std::string::npos || sp1 > linend) return false;
   size_t sp2 = s.find(' ',sp1 + 1);
   if(sp2 == std::string::npos || sp2 > linend) return false;
   req.method = s.substr(0,sp1);
   req.path = s.substr(sp1 +1 ,sp2 - sp1 - 1);
   req.version = s.substr(sp2+1,linend - sp2-1);
    if (req.method.empty() || req.path.empty()) return false;
    if (req.version != "HTTP/1.1") return false;

    //headers
    size_t i = linend + 2;
    while(true){
        if (i + 1 < s.size() && s[i] == '\r' && s[i + 1] == '\n') {
            i += 2;
            break;
        }
        size_t finligne = s.find("\r\n",i);
        if(finligne == std::string::npos) return false;
        size_t dbdots = s.find(':',i);
        if(dbdots == std::string::npos || dbdots > finligne) return false;
        std::string h = s.substr(i,dbdots-i);
        size_t xo = dbdots+1;
        while(s[xo] == ' ' && xo < finligne){
            xo++;
        }
        std::string c = s.substr(xo,finligne - xo);
        req.headers[h] = c;
        i = finligne +2;
    }
    //body
    size_t len = 0;
    auto it = req.headers.find("Content-Length");
    if (it != req.headers.end()) {
        const std::string& v = it->second;
        if (v.empty() || v.size() > 8 ||
            !std::all_of(v.begin(), v.end(),
                        [](unsigned char c) { return std::isdigit(c); })) {
            return false;
        }
        len = std::stoul(v);                   
        if (len > MAX_BODY_SIZE) return false;
    }
    if (s.size() - i < len) return false; 
    req.body = s.substr(i, len);
    return true;
}


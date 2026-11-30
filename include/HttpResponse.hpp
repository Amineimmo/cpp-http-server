#include <string>
#include <map>

struct HTTPresponse {
    std::string version = "HTTP/1.1";
    int status_code = 200;
    std::string status_text = "OK";
    std::map<std::string, std::string> headers;
    std::string body;
};

std::string toString(const HTTPresponse& res){
    std::string s ="";
    //response line fiha version status and text
    s+= res.version + " " + std::to_string(res.status_code) + " " + res.status_text + "\r\n";
    for(const auto& p : res.headers){
        s+= p.first + ": " + p.second + "\r\n";
    }
    s+= "\r\n";
    s+= res.body;
    return s;
}
#include <string>
#include <map>

struct HTTPresponse {
    
    std::string version = "HTTP/1.1";
    int status_code = 200;
    std::string status_text = "OK";
    std::map<std::string, std::string> headers;
    std::string body;
};
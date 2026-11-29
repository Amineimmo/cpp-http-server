#include "../include/server.hpp"





int main(){
    Server s("127.0.0.1",5001);
    s.start();
    s.run();
}
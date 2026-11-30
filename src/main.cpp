#include "../include/server.hpp"





int main(){
    Server s("127.0.0.1",43432);
    if(s.start()){
        s.run();
    }
}
#include "../include/server.hpp"





int main(){
    Server s("0.0.0.0",43432);
    if(s.start()){
        s.run();
    }
}
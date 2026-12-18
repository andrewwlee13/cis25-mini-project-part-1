#include "ogre.h"
#include <iostream>
#include <string> 
#include <stdexcept>
#include <cstdlib>
using namespace std;

int main(){
    Room SB1;
    Player Falcon;
    SB1.makeMap();

    SB1.setPlayer(&Falcon);
    Falcon.setCurrentRoom(&SB1);

    SB1.updateMap();

    while(Falcon.active){

    Falcon.tryMove();
    SB1.updateMap();
    
    }

    return 0;
};

#include "ogre.h"
#include <iostream>
#include <string> 
#include <stdexcept>
#include <cstdlib>
using namespace std;

void print(string words){
    cout << "\n" << words << endl;
}

Player::Player(){};

Player::~Player(){};

void Player:: setx(int newx){
    x = newx;
}

void Player:: sety(int newy){
    y = newy;
}

int Player:: getx(){
    return x;
}

int Player:: gety(){
    return y;
}

bool Player:: tryMove(){
    char key = ' ';
    print("enter a direction w, a, s, or d or type 'p' to end game");
    cin >> key;
    print("");

    // if(key != 'w' && key != 'a' && key != 's' && key != 'd'){  // debug: Cursor Grok 4.6
    //     return false;  // debug: Cursor Grok 4.6
    // };  // debug: Cursor Grok 4.6
    // if(key == 'p'){  // debug: Cursor Grok 4.6
    //     active = false;  // debug: Cursor Grok 4.6
    // };  // debug: Cursor Grok 4.6
    if(key == 'p'){  // debug: Cursor Grok 4.6
        active = false;  // debug: Cursor Grok 4.6
        return false;  // debug: Cursor Grok 4.6
    };  // debug: Cursor Grok 4.6
    if(key != 'w' && key != 'a' && key != 's' && key != 'd'){  // debug: Cursor Grok 4.6
        return false;  // debug: Cursor Grok 4.6
    };  // debug: Cursor Grok 4.6

    int newy = y;
    int newx = x;

    if(key=='w'){
        newy--;
    } else if (key=='s'){
        newy++;
    } else if(key=='d'){
        newx++;
    } else if(key=='a'){
        newx--;
    };

    if(currentRoom->getChar(newx, newy) != ' '){
        return false;
    };

    setx(newx);
    sety(newy);

    return true;
}

void Player:: setCurrentRoom(Room* r){
    currentRoom = r;
}



Room::Room(): numR(0), lenR(0) {
    print("enter map height as integer");
    cin >> numR;
    print("enter map length as integer");
    cin >> lenR;
};

Room::~Room(){
        if(map == nullptr){
            return;
        }
        for(int i = 0; i < numR; i++){
            delete[] map[i];
            map[i] = nullptr;
        }
        delete[] map;
        map = nullptr;
};

void Room:: setPlayer(Player* p){
    player = p;
}

char Room:: getChar(int newx, int newy){
    return map[newy][newx];
}

void Room::makeMap(){
    
    map = new char*[numR];

    for(int a = 0; a < numR; a++){
        char* row = new char[lenR];
        map[a] = row;
    };

    for(int i = 0; i < numR; i++){ 
        for(int j = 0; j < lenR; j++){
            double b = static_cast<double>(rand()) / RAND_MAX;
            if(b <= .1625){
                map[i][j] = '#';
            } else {
                map[i][j] = ' ';
            };
        };
    };

    for(int j = 0; j < lenR; j++){
        map[0][j] = '#';
    };

    for(int j = 0; j < lenR; j++){
        map[numR-1][j] = '#';
    };

    map[1][0] = '#';
    map[1][lenR - 1] = '#';

    for(int i = 0; i < numR; i++){
        map[i][0] = '#';
        map[i][lenR-1] = '#';
    };

    for(int j = 1; j < lenR-1; j++){
        map[1][j] = ' ';       
        map[numR-2][j] = ' ';
    };

    for(int i = 1; i < numR - 1; i++){
        map[i][1] = ' ';
        map[i][lenR-2] = ' ';
    };

}

void Room::editMap(){
    int x = player->getx();
    int y = player->gety();
    
    // for(int i = y - 1; i < y + 1; i++){  // debug: Cursor Grok 4.6
    for(int i = y - 1; i <= y + 1; i++){  // debug: Cursor Grok 4.6
        if(map[i][x] == '@'){
        map[i][x] = ' ';
        };
    };
    // for(int j = x - 1; j < x + 1; j++){  // debug: Cursor Grok 4.6
    for(int j = x - 1; j <= x + 1; j++){  // debug: Cursor Grok 4.6
        if(map[y][j] == '@'){
        map[y][j] = ' ';
        };
    };

    map[y][x] = '@';
}

void Room::drawMap(){

    for(int i = 0; i < numR; i++){
        for(int j = 0; j < lenR; j++){
            cout << map[i][j];
        };
        cout << endl;
    };

    cout << "\n\n";

}

void Room:: updateMap(){
    editMap();
    drawMap();
    
}

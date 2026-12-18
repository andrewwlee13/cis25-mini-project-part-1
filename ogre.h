# ifndef OGRE_H
# define OGRE_H

#include <string>

class Room;

class Player{
    private: 
        int x = 1;
        int y = 1;
        Room* currentRoom = nullptr;

    public:
        Player();
       ~Player();

        void setx(int);
        void sety(int);
        int getx();
        int gety();

        bool tryMove();
        void setCurrentRoom(Room*);

        bool active = true;
};

class Room{
    private:
        int numR = 0;
        int lenR = 0;
        char** map = nullptr;
        Player* player = nullptr;

    public:

        Room();
       ~Room();

       void setPlayer(Player*);
       void makeMap();
       void editMap();
       void drawMap();
       void updateMap();

       char getChar(int, int);

};

void print(std::string words);

#endif

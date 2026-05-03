#pragma once
#include "Player.h"
#include <string>
using namespace std;

class Location {
protected:
    string locationName;
    string locationDescription;
    bool isVisited;
    
public:
    Location();
    Location(string name, string desc);
    virtual ~Location() {}
    
    virtual void showInfo() = 0;
    virtual int handleInput(Player* player) = 0;
    
    string getName() const { return locationName; }
    string getDescription() const { return locationDescription; }
    bool getIsVisited() const { return isVisited; }
    
    void setVisited(bool visited) { isVisited = visited; }
};
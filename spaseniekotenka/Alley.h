#pragma once
#include "Location.h"

class Alley : public Location {
private:
    bool kittenFed;
    bool hasEncounter;
    
public:
    Alley();
    void showInfo() override;
    int handleInput(Player* player) override;
    
private:
    int exploreAlley(Player* player);
    int approachKitten(Player* player);
};
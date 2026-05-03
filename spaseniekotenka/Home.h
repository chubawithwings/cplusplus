#pragma once
#include "Location.h"

class Home : public Location {
private:
    bool kittenAtHome;
    bool gameCompleted;
    
public:
    Home();
    void showInfo() override;
    int handleInput(Player* player) override;
    
    bool bringKitten() { kittenAtHome = true; return true; }
    bool hasKitten() const { return kittenAtHome; }
};
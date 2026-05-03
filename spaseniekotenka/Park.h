#pragma once
#include "Location.h"

class Park : public Location {
private:
    bool vendorHelped;
    bool benchRested;
    
public:
    Park();
    void showInfo() override;
    int handleInput(Player* player) override;
};
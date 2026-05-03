#pragma once
#include "Alley.h"
#include "Park.h"
#include "Home.h"
#include <vector>

class Game {
private:
    Player player;
    Location* locations[3]; 
    int currentLocation;
    bool gameOver;
    int endingType; // 1-плохая, 2-хорошая, 3-нейтральная
    int gameTime;
    
public:
    Game();
    ~Game();
    
    void startGame();
    void update();
    void showEnding() const;
    bool isGameOver() const { return gameOver; }
};
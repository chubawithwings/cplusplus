#include "Game.h"
#include <iostream>
using namespace std;

int main() {
    #ifdef _WIN32
        system("chcp 65001 > nul");
    #endif
    
    Game game;
    game.startGame();
    
    while (!game.isGameOver()) {
        game.update();
    }
    
    game.showEnding();
    
    cout << "\nНажмите Enter для выхода...";
    cin.ignore();
    cin.get();
    
    return 0;
}
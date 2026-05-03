#include "Game.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

Game::Game() : currentLocation(0), gameOver(false), endingType(0), gameTime(0) {
    srand(time(0));
    locations[0] = new Alley();
    locations[1] = new Park();
    locations[2] = new Home();
}

Game::~Game() {
    for (int i = 0; i < 3; i++) delete locations[i];
}

void Game::startGame() {
    cout << " " << endl;
    cout << "   СПАСЕНИЕ КОТЕНКА ПУПСИКА" << endl;
    cout << " " << endl;
    
    string name;
    cout << "\nВаше имя: ";
    getline(cin, name);
    player.setName(name);
    
    cout << "\nПравила:" << endl;
    cout << "- У вас 3 жизни" << endl;
    cout << "- Можно нести 10 предметов" << endl;
    cout << "- Спасите котенка!" << endl;
    cout << " " << endl;
}

void Game::update() {
    if (gameOver) return;
    
    gameTime++;
    if (gameTime > 20) {
        cout << "\nВремя вышло!" << endl;
        endingType = 4;
        gameOver = true;
        return;
    }
    
    cout << "\n   Ход " << gameTime << "   " << endl;
    cout << "Локация: " << locations[currentLocation]->getName() << endl;
    
    if (!player.isAlive()) {
        endingType = 1;
        gameOver = true;
        return;
    }
    
    int next = locations[currentLocation]->handleInput(&player);
    
    if (next == -1) {
        endingType = 3;
        gameOver = true;
    } else if (next == -2) {
        endingType = 2;
        gameOver = true;
    } else if (next == -3) {
        endingType = 3;
        gameOver = true;
    } else if (next >= 0 && next < 3) {
        // Если идем домой с кормом
        if (next == 2 && player.hasItem("Кошачий корм")) {
            Home* home = dynamic_cast<Home*>(locations[2]);
            if (home) {
                home->bringKitten();
                cout << "\nВы принесли котенка домой!" << endl;
            }
        }
        currentLocation = next;
    }
    
    if (!gameOver) {
        cout << "\nНажмите Enter...";
        cin.ignore();
        cin.get();
    }
}

void Game::showEnding() const {
    cout << "  " << endl;
    cout << "        ИГРА ОКОНЧЕНА" << endl;
    cout << " " << endl;
    
    cout << "\nИтоги:" << endl;
    player.showStatus();
    cout << "Ходов: " << gameTime << endl;
    
    cout << "\nКонцовка: ";
    switch(endingType) {
        case 1:
            cout << "ПРОИГРЫШ" << endl;
            cout << "Вы не смогли помочь котенку..." << endl;
            break;
        case 2:
            cout << "ПОБЕДА" << endl;
            cout << "Вы спасли котенка! Новый друг!" << endl;
            break;
        case 3:
            cout << "НЕЙТРАЛЬНАЯ" << endl;
            cout << "Вернулись домой без котенка." << endl;
            break;
        case 4:
            cout << "ТАЙМ-АУТ" << endl;
            cout << "Слишком долго думали..." << endl;
            break;
    }
    
    cout << "\nСпасибо за игру!" << endl;
    cout << " " << endl;
}
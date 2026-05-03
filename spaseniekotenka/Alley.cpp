#include "Alley.h"
#include <iostream>
using namespace std;

Alley::Alley() : Location("Темный переулок", 
    "Грязный переулок. Слышно мяуканье."), 
    kittenFed(false), hasEncounter(false) {}

void Alley::showInfo() {
    cout << "\n=== " << locationName << " ===" << endl;
    cout << locationDescription << endl;
    if (isVisited) cout << "[Вы уже были здесь]" << endl;
}

int Alley::handleInput(Player* player) {
    showInfo();
    setVisited(true);
    
    cout << "\n1. Исследовать переулок" << endl;
    cout << "2. Искать котенка" << endl;
    cout << "3. Уйти в парк" << endl;
    cout << "4. Инвентарь" << endl;
    cout << "5. Использовать предмет" << endl;
    cout << "6. Статус" << endl;
    cout << "7. Домой" << endl;
    
    int choice;
    cout << "Выбор: ";
    if (!(cin >> choice)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Ошибка ввода!" << endl;
        return 0;
    }
    
    switch(choice) {
        case 1: return exploreAlley(player);
        case 2: return approachKitten(player);
        case 3: 
            cout << "\nИдем в парк" << endl;
            return 1;
        case 4:
            player->showInventory();
            return 0;
        case 5: {
            if (player->getItemCount() == 0) {
                cout << "\nИнвентарь пуст!" << endl;
                return 0;
            }
            
            cout << "\nВыберите предмет (1-" << player->getItemCount() << "): ";
            int idx;
            cin >> idx;
            
            if (idx < 1 || idx > player->getItemCount()) {
                cout << "Неверный номер!" << endl;
                return 0;
            }
            
            int effect = player->useItem(idx - 1);
            if (effect > 0 && player->getHealth() < player->getMaxHealth()) {
                player->addHealth(effect);
            }
            return 0;
        }
        case 6:
            player->showStatus();
            return 0;
        case 7:
            cout << "\nВозвращаемся домой" << endl;
            return 2;
        default:
            cout << "\nНеверный выбор!" << endl;
            return 0;
    }
}

int Alley::exploreAlley(Player* player) {
    cout << "\nИсследуем переулок..." << endl;
    
    if (!hasEncounter) {
        cout << "Нашли котенка у мусорного бака!" << endl;
        hasEncounter = true;
    } else {
        cout << "Котенок все еще здесь." << endl;
    }
    
    cout << "\n1. Погладить" << endl;
    cout << "2. Оставить" << endl;
    cout << "3. Покормить" << endl;
    cout << "4. Назад" << endl;
    
    int choice;
    cout << "Выбор: ";
    cin >> choice;
    
    switch(choice) {
        case 1:
            cout << "\nКотенок царапает вас!" << endl;
            player->takeDamage(1);
            return 0;
        case 2:
            cout << "\nОставляем котенка" << endl;
            return 0;
        case 3:
            if (player->hasItem("Кошачий корм")) {
                cout << "\nКормим котенка! Он доволен." << endl;
                player->addHealth(1);
                kittenFed = true;
                return 2; // Идем домой
            } else {
                cout << "\nНет корма!" << endl;
                return 0;
            }
        case 4:
            return 0;
        default:
            cout << "Неверный выбор!" << endl;
            return 0;
    }
}

int Alley::approachKitten(Player* player) {
    cout << "\nИщем котенка..." << endl;
    cout << "Нашли! Он голоден." << endl;
    
    if (player->hasItem("Кошачий корм")) {
        cout << "Кормим и забираем с собой!" << endl;
        player->addHealth(1);
        return 2;
    } else {
        cout << "Нужно найти корм!" << endl;
        return 1; // Идем в парк
    }
}
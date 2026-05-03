#include "Home.h"
#include <iostream>
using namespace std;

Home::Home() : Location("Дом", "Уютный дом."), 
              kittenAtHome(false), gameCompleted(false) {}

void Home::showInfo() {
    cout << "\n=== " << locationName << " ===" << endl;
    cout << locationDescription;
    if (kittenAtHome) cout << "\nЗдесь живет ваш котенок!";
    cout << endl;
    if (isVisited) cout << "[Добро пожаловать домой!]" << endl;
}

int Home::handleInput(Player* player) {
    showInfo();
    setVisited(true);
    
    if (kittenAtHome && !gameCompleted) {
        gameCompleted = true;
        return -2; 
    }
    
    cout << "\n1. Отдохнуть" << endl;
    cout << "2. Решить про котенка" << endl;
    cout << "3. Выйти" << endl;
    cout << "4. Завершить игру" << endl;
    cout << "5. Инвентарь" << endl;
    cout << "6. Статус" << endl;
    
    int choice;
    cout << "Выбор: ";
    if (!(cin >> choice)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Ошибка ввода!" << endl;
        return 0;
    }
    
    switch(choice) {
        case 1:
            cout << "\nОтдыхаем дома" << endl;
            if (player->getHealth() < player->getMaxHealth()) {
                player->addHealth(1);
            }
            return 0;
            
        case 2:
            cout << "\n1. Вернуться за котенком" << endl;
            cout << "2. Позвонить в службу" << endl;
            cout << "3. Не вмешиваться" << endl;
            
            int subChoice;
            cout << "Выбор: ";
            cin >> subChoice;
            
            if (subChoice == 1) return 0; // В переулок
            if (subChoice == 2) return -3; // Нейтральная
            if (subChoice == 3) return -1; // Завершение
            
            cout << "Неверный выбор!" << endl;
            return 0;
            
        case 3:
            cout << "\nКуда идти?" << endl;
            cout << "1. Переулок" << endl;
            cout << "2. Парк" << endl;
            
            int dest;
            cout << "Выбор: ";
            cin >> dest;
            return dest - 1;
            
        case 4:
            return -1; // Нейтральная
            
        case 5:
            player->showInventory();
            return 0;
            
        case 6:
            player->showStatus();
            return 0;
            
        default:
            cout << "\nНеверный выбор!" << endl;
            return 0;
    }
}
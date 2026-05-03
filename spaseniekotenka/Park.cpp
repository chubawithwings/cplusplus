#include "Park.h"
#include <iostream>
#include <cstdlib>
#include <ctime>
using namespace std;

Park::Park() : Location("Городской парк", 
    "Красивый парк. Есть ларек."), 
    vendorHelped(false), benchRested(false) {
    srand(time(0));
}

void Park::showInfo() {
    cout << "\n=== " << locationName << " ===" << endl;
    cout << locationDescription << endl;
    if (isVisited) cout << "[Вы уже были здесь]" << endl;
}

int Park::handleInput(Player* player) {
    showInfo();
    setVisited(true);
    
    cout << "\n1. К ларьку" << endl;
    cout << "2. Погулять" << endl;
    cout << "3. Отдохнуть" << endl;
    cout << "4. В переулок" << endl;
    cout << "5. Домой" << endl;
    cout << "6. Инвентарь" << endl;
    cout << "7. Статус" << endl;
    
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
            if (!vendorHelped) {
                cout << "\nПродавец дает корм и молоко" << endl;
                Item catFood("Кошачий корм", "Корм для котят", true, 1);
                Item milk("Молоко", "Свежее молоко", true, 1);
                player->addItem(catFood);
                player->addItem(milk);
                vendorHelped = true;
            } else {
                cout << "\nПродавец уже помог" << endl;
            }
            return 0;
            
        case 2: {
            cout << "\nГуляем..." << endl;
            int event = rand() % 3;
            if (event == 0) {
                cout << "Напали голуби!" << endl;
                player->takeDamage(1);
            } else if (event == 1) {
                cout << "Нашли монетку!" << endl;
                Item coin("Монетка", "На удачу", false, 0);
                player->addItem(coin);
            } else {
                cout << "Приятная прогулка" << endl;
            }
            return 0;
        }
            
        case 3:
            if (!benchRested) {
                cout << "\nОтдыхаем на лавочке" << endl;
                player->addHealth(1);
                benchRested = true;
            } else {
                cout << "\nУже отдыхали здесь" << endl;
            }
            return 0;
            
        case 4:
            cout << "\nВозвращаемся в переулок" << endl;
            return 0;
            
        case 5:
            cout << "\nИдем домой" << endl;
            return 2;
            
        case 6:
            player->showInventory();
            return 0;
            
        case 7:
            player->showStatus();
            return 0;
            
        default:
            cout << "\nНеверный выбор!" << endl;
            return 0;
    }
}
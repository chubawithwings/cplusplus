#include "Player.h"
#include <iostream>
#include <iomanip>
using namespace std;

Player::Player() : health(3), maxHealth(3), itemCount(0) {
    playerName = "Игрок";
    cout << "Игрок создан!" << endl;
}

Player::~Player() {
    cout << "Игрок " << playerName << " завершил игру." << endl;
}

void Player::addHealth(int amount) {
    health += amount;
    if (health > maxHealth) health = maxHealth;
    cout << "Здоровье +" << amount << ". Теперь " << health << "/" << maxHealth << " HP" << endl;
}

void Player::takeDamage(int amount) {
    health -= amount;
    if (health < 0) health = 0;
    cout << "Урон " << amount << "! Осталось " << health << "/" << maxHealth << " HP" << endl;
}

bool Player::addItem(Item newItem) {
    if (itemCount < 10) {
        inventory[itemCount] = newItem;
        itemCount++;
        cout << "Добавлен: \"" << newItem.getName() << "\"" << endl;
        return true;
    }
    cout << "Инвентарь полон! Максимум 10 предметов." << endl;
    return false;
}

bool Player::removeItem(int index) {
    if (index < 0 || index >= itemCount) {
        cout << "Неверный индекс!" << endl;
        return false;
    }
    
    cout << "Удален: \"" << inventory[index].getName() << "\"" << endl;
    
    for (int i = index; i < itemCount - 1; i++) {
        inventory[i] = inventory[i + 1];
    }
    itemCount--;
    return true;
}

Item* Player::getItem(int index) {
    if (index < 0 || index >= itemCount) return nullptr;
    return &inventory[index];
}

void Player::showInventory() const {
    cout << "\n" << string(40, '=') << endl;
    cout << "ИНВЕНТАРЬ (" << itemCount << "/10 предметов):" << endl;
    cout << string(40, '-') << endl;
    
    if (itemCount == 0) {
        cout << "Пусто" << endl;
    } else {
        for (int i = 0; i < itemCount; i++) {
            cout << i+1 << ". " << inventory[i].getName() 
                 << " - " << inventory[i].getDescription();
            if (inventory[i].getIsUsable()) {
                cout << " [Используемый]";
            }
            cout << endl;
        }
    }
    cout << string(40, '=') << endl;
}

bool Player::hasItem(string itemName) const {
    for (int i = 0; i < itemCount; i++) {
        if (inventory[i].getName() == itemName) return true;
    }
    return false;
}

int Player::useItem(int index) {
    if (index < 0 || index >= itemCount) {
        cout << "Неверный индекс!" << endl;
        return 0;
    }
    
    if (!inventory[index].getIsUsable()) {
        cout << "Этот предмет нельзя использовать!" << endl;
        return 0;
    }
    
    cout << inventory[index].use() << endl;
    int value = inventory[index].getValue();
    
    if (value != 0) {
        removeItem(index);
    }
    
    return value;
}

void Player::showStatus() const {
    cout << "\n" << string(40, '=') << endl;
    cout << "СТАТУС ИГРОКА:" << endl;
    cout << string(40, '-') << endl;
    cout << "Имя: " << playerName << endl;
    cout << "Здоровье: " << health << "/" << maxHealth << endl;
    cout << "Предметы: " << itemCount << "/10" << endl;
    cout << string(40, '=') << endl;
}
#pragma once
#include "Item.h"
#include <string>
using namespace std;

class Player {
private:
    string playerName;
    int health;
    int maxHealth;
    Item inventory[10]; 
    int itemCount;
    
public:
    Player();
    
    void setName(string n) { playerName = n; }
    string getName() const { return playerName; }
    
    void addHealth(int amount);
    void takeDamage(int amount);
    int getHealth() const { return health; }
    int getMaxHealth() const { return maxHealth; }
    bool isAlive() const { return health > 0; }
    
    bool addItem(Item newItem);
    bool removeItem(int index);
    Item* getItem(int index);
    void showInventory() const;
    int getItemCount() const { return itemCount; }
    bool hasItem(string itemName) const;
    
    int useItem(int index);
    void showStatus() const;
    
    ~Player();
};
#pragma once
#include <string>
using namespace std;

class Item {
private:
    string name;
    string description;
    bool isUsable;
    int value;
    
public:
    Item();
    Item(string n, string d, bool usable = false, int val = 0);
    
    string getName() const { return name; }
    string getDescription() const { return description; }
    bool getIsUsable() const { return isUsable; }
    int getValue() const { return value; }
    
    void setInfo(string n, string d);
    void setUsable(bool usable, int val = 0);
    
    string use();
};
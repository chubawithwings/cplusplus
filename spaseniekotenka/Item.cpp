#include "Item.h"
#include <iostream>
using namespace std;

Item::Item() : name("Пусто"), description("Ничего нет"), isUsable(false), value(0) {}

Item::Item(string n, string d, bool usable, int val) 
    : name(n), description(d), isUsable(usable), value(val) {}

void Item::setInfo(string n, string d) {
    name = n;
    description = d;
}

void Item::setUsable(bool usable, int val) {
    isUsable = usable;
    value = val;
}

string Item::use() {
    return isUsable ? "Вы использовали: " + name : "Этот предмет нельзя использовать";
}

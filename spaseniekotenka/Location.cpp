#include "Location.h"

Location::Location() : locationName("Неизвестно"), 
                      locationDescription("Нет описания"), 
                      isVisited(false) {}

Location::Location(string name, string desc) : 
    locationName(name), locationDescription(desc), isVisited(false) {}
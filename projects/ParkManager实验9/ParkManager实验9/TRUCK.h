#pragma once
#include <string>
#include "AUTOMOBILE.h"

class Truck : public Automobile {
public:
    double weight = 0;
    Truck(string name, double weight) : Automobile(name), weight(weight) {}
    int pay() { return 3; }
    void leave(Park* park) {
        Automobile::leave(park, pay());
    }
};
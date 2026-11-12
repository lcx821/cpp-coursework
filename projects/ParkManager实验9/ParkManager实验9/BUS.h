#pragma once
#include "AUTOMOBILE.h"
#include <string>

class Bus : public Automobile {
public:
    int num = 0;
    Bus(string name, int num) : Automobile(name), num(num) {}
    int pay() { return 2; }
    void leave(Park* park) {
        Automobile::leave(park, pay());
    }
};
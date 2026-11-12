#pragma once
#include "AUTOMOBILE.h"
#include <string>
using namespace std;

class Car : public Automobile {
public:
    string brand;
    Car(string name, string brand) : Automobile(name), brand(brand) {
    }
    int pay() { return 1; }
    void leave(Park* park) {
        Automobile::leave(park, pay());
    }
};
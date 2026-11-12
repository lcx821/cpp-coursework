#pragma once
#include <string>
using namespace std;

class Park;

class Automobile {
public:
    string name;
    int count = -1;
    Automobile(string name) : name(name) {};
    void enter(Park* park);
    void leave(Park* park, int fee);
}; // Æû³µÀà
#include "AUTOMOBILE.h"
#include "PARK.h"
#include <iostream>

using namespace std;

void Automobile::enter(Park* park) {
    if (park->n > park->i) {
        count = park->parkenter(this);
        cout << name << "进入停车场，分配停车位" << endl;
    }
    else {
        cout << "无法为" << name << "分配停车位" << endl;
    }

} //进入停车场
void Automobile::leave(Park* park, int fee) {
    park->parkleave(this, fee);
    cout << name << "离开停车场，缴纳停车费" << fee << "元" << endl;
    //park->income += fee;
}//离开停车场
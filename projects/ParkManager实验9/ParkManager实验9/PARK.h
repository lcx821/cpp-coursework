#pragma once
#include "AUTOMOBILE.h"
#include <iostream>
using namespace std;

class Automobile;

class Park {
public:
    int n = 0; // 停车位数量
    int i = 0; // 已占用停车位数量
    int income = 0; // 停车费收入
    Automobile** spaces;

    Park(int n) : n(n) {
        spaces = new Automobile * [n];
        for (int i = 0; i < n; i++) {
            spaces[i] = NULL;
        }
    }
    ~Park() {
        delete[] spaces;
    }
    int parkenter(Automobile* car1) {
        i++;
        int j = 0;
        for (; j < n; j++) {
            if (spaces[j] == NULL) {
                spaces[j] = car1;
                break;
            }
        }
        return j;
    }
    void parkleave(Automobile* car2, int fee) {
        income += fee;
        i--;
        spaces[car2->count] = NULL;
    }
    void showInfo() {
        cout << "停车场目前停放了" << i << "辆汽车：";
        for (int j = 0; j < n; j++) {
            if (spaces[j] != NULL) cout << spaces[j]->name << ',';
        }
        cout << "共收入" << income << "元停车费" << endl;
    }
};  //停车场类
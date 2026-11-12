// ParkManager实验9.cpp : 此文件包含 "main" 函数。程序执行将在此处开始并结束。
//

#include <iostream>
#include "PARK.h"
#include "AUTOMOBILE.h"
#include "CAR.h"
#include "TRUCK.h"
#include "BUS.h"
using namespace std;

int main()
{

    /*spaces[i] = &car1;
    delete[] spaces;*/
    int N = 0;
    cout << "请输入停车位数量：";
    cin >> N;// 输入停车位数量，此处输入2 
    Park* park = new Park(N);// 创建一个停车场对象 
    Car car1("鲁B-12345", "奥迪A6");  // 创建轿车对象 
    car1.enter(park);
    // car1进入停车场，分配停车位 
    Truck truck("鲁B-23456", 15);  // 创建卡车对象 
    truck.enter(park);   // truck进入停车场，分配车位 
    car1.leave(park);   // car1离开停车场，缴纳停车费 
    Bus bus("鲁B-34567", 50);  // 创建公交车对象 
    bus.enter(park);   // bus进入停车场，分配车位 
    /* 显示当前停放的车辆的车牌号码，以及当前的全部停车费收入*/
    park->showInfo();
    Car car2("鲁B-45678", "宝马320");  // 创建轿车对象 
    car2.enter(park);
    // car2进入停车场，分配停车位。因为没有空余停车位，所以无法分配 
    bus.leave(park);  // bus离开停车场，缴纳停车费 
    truck.leave(park);  // truck离开停车场，缴纳停车费 
    /* 显示当前停放的车辆的车牌号码，以及当前的全部停车费收入*/
    park->showInfo();
    delete park;
    return 0;
}

// 运行程序: Ctrl + F5 或调试 >“开始执行(不调试)”菜单
// 调试程序: F5 或调试 >“开始调试”菜单

// 入门使用技巧: 
//   1. 使用解决方案资源管理器窗口添加/管理文件
//   2. 使用团队资源管理器窗口连接到源代码管理
//   3. 使用输出窗口查看生成输出和其他消息
//   4. 使用错误列表窗口查看错误
//   5. 转到“项目”>“添加新项”以创建新的代码文件，或转到“项目”>“添加现有项”以将现有代码文件添加到项目
//   6. 将来，若要再次打开此项目，请转到“文件”>“打开”>“项目”并选择 .sln 文件

// ParkManager.cpp : 此文件包含 "main" 函数。程序执行将在此处开始并结束。
//

#include <iostream>
#include <string>
using namespace std;

class Park;
class Car;
class Truck;
class Bus;

class Automobile {
public:
    string name;
    int count = -1;
    Automobile(string name) : name(name) {};
    void enter(Park* park) ;
    void leave(Park* park, int fee) ;
}; // 汽车类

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

class Truck : public Automobile {
public:
    double weight = 0;
    Truck(string name, double weight) : Automobile(name), weight(weight){}
    int pay() { return 3; }
    void leave(Park* park) {
        Automobile::leave(park, pay());
    }
};

class Bus : public Automobile {
public:
    int num = 0;
    Bus(string name, int num) : Automobile(name), num(num) {}
    int pay() { return 2; }
    void leave(Park* park) {
        Automobile::leave(park, pay());
    }
};

class Park {
public:
	int n = 0; // 停车位数量
	int i = 0; // 已占用停车位数量
	int income = 0; // 停车费收入
    Automobile** spaces;
    
	Park(int n) : n(n) {
        spaces = new Automobile * [n];
        for(int i = 0; i < n; i++) {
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
    void parkleave(Automobile* car2,int fee) {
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

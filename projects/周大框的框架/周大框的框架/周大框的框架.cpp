// 周大框的框架.cpp : 此文件包含 "main" 函数。程序执行将在此处开始并结束。
//

#include <iostream>
#include <iomanip>
#include "Array.h"
#include "Shape.h"
#include "Circle.h"
#include "Rectangle.h"
#include "RightTriangle.h"
using namespace std;

Array<Shape*> shapes(0);	// 定义一个全局数组对象，用于存放各种图形对象的指针

bool operator<(Shape& s1, Shape& s2) {
    return s1.getPerimeter() < s2.getPerimeter();
}

int choose() {
	int i = shapes.getSize();	// 从数组最后一个元素开始比较
	shapes.resize(i + 1);	// 将数组大小增加1，为新元素腾出空间
	cout << "请选择要添加的图形类型：1.圆 2.矩形 3.三角形 -1.退出" << endl;
	int op = 0;
	cin >> op;
	switch (op) {
	case 1: {
		double r;
		cout << "请输入圆的半径：";
		cin >> r;
		shapes[i] = new Circle(r);	// 创建一个Circle对象，并将其存入数组
		break;
	}
	case 2: {
		double w, h;
		cout << "请输入矩形的宽度和高度：";
		cin >> w >> h;
		shapes[i] = new Rectangle(w, h);	// 创建一个Rectangle对象，并将其指针存入数组
		break;
	}
	case 3: {
		double a, b;
		cout << "请输入直角三角形的两条直角边：";
		cin >> a >> b;
		shapes[i] = new RightTriangle(a, b);	// 创建一个RightTriangle对象，并将其指针存入数组
		break;
	}
	default:
		shapes.resize(i);	// 如果输入的选项无效，则将数组大小恢复到原来的值，丢弃新元素
		return 0;
	}
	return 1;
}

void sortShapes() {
	int n = shapes.getSize();
	for (int i = 0; i < n - 1; i++) {
		for (int j = 0; j < n - 1 - i; j++) {
			if (*shapes[j] < *shapes[j + 1]) {	// 使用重载的">"运算符比较两个Shape对象的周长
				Shape* temp = shapes[j];
				shapes[j] = shapes[j + 1];
				shapes[j + 1] = temp;
			}
		}
	}
}

void printShapes() {
	int n = shapes.getSize();
	for (int i = 0; i < n; i++) {
		cout << i + 1 << '.';
		if (dynamic_cast<Circle*>(shapes[i]) != nullptr) {	// 判断当前Shape对象是否为Circle类型
			cout << "圆，半径" << dynamic_cast<Circle*>(shapes[i])->getradius() << ",周长：" << fixed << setprecision(2) <<  shapes[i]->getPerimeter() << endl;
		} else if (dynamic_cast<Rectangle*>(shapes[i]) != nullptr) {	// 判断当前Shape对象是否为Rectangle类型
			cout << "矩形，宽度" << dynamic_cast<Rectangle*>(shapes[i])->getWidth() << "，高度" << dynamic_cast<Rectangle*>(shapes[i])->getHeight() << ",周长：" << fixed << setprecision(2) << shapes[i]->getPerimeter() << endl;
		} else if (dynamic_cast<RightTriangle*>(shapes[i]) != nullptr) {	// 判断当前Shape对象是否为RightTriangle类型
			cout << "三角形，直角边" << dynamic_cast<RightTriangle*>(shapes[i])->getSideA() << "，直角边" << dynamic_cast<RightTriangle*>(shapes[i])->getSideB() << ",周长：" << fixed << setprecision(2) << shapes[i]->getPerimeter() << endl;
		}
	}
}

int main()
{
    while(choose()){}
	sortShapes();
	printShapes();

	int n = shapes.getSize();
	for (int i = 0; i < n; i++)
	{
		delete shapes[i];
	}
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

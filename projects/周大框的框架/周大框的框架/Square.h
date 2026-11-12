#pragma once
#include "Shape.h"

class Square : public Shape {
private:
		double side = 3; // 正方形的边长
	int classId() override { // 重写基类的纯虚函数，返回类的ID
		return 4; // 正方形的类ID为4
	}
public:
	Square(double price) : side(3) { this->price = price; } // 构造函数，初始化边长
	double getPerimeter() override { // 重写基类的纯虚函数，计算正方形的周长
		return 4 * side; // 周长公式：P = 4s
	}
	double getSide() const { // 获取正方形的边长
		return side;
	}
};
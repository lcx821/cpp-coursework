#pragma once
#include "Shape.h"
#include <cmath>

class RightTriangle : public Shape {
	private:
	double a = 3;	// 直角三角形的两条直角边
	double b = 3;
	int classId() override {	// 重写基类的纯虚函数，返回类的ID
		return 3;	// 直角三角形的类ID为3
	}
public:
	RightTriangle(double price) : a(3), b(3) { this->price = price; }	// 构造函数，初始化两条直角边
	double getPerimeter() override {	// 重写基类的纯虚函数，计算直角三角形的周长
		double c = sqrt(a * a + b * b);	// 计算斜边长度，使用勾股定理：c = √(a² + b²)
		return a + b + c;	// 周长公式：P = a + b + c
	}
	double getSideA() const {	// 获取直角三角形的直角边a
		return a;
	}
	double getSideB() const {	// 获取直角三角形的直角边b
		return b;
	}
};
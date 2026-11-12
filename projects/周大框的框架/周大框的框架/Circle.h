#pragma once
#include "Shape.h"

class Circle : public Shape {
	private:
		double r = 3;	// 圆的半径
		int classId() override {	// 重写基类的纯虚函数，返回类的ID
			return 1;	// 圆的类ID为1
		}
public:
	Circle(double price) {
		this->price = price;	// 通过公有或受保护的方式访问基类成员
	}
	double getPerimeter() override {	// 重写基类的纯虚函数，计算圆的周长
		return 2 * 3.14159265358979323846 * r;	// 周长公式：C = 2πr
	}
	double getradius() const {	// 获取圆的半径
		return r;
	}
};
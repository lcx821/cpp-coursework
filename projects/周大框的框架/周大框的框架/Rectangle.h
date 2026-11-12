#pragma once
#include "Shape.h"

class Rectangle : public Shape {
	private:
	double width = 3;	// 矩形的宽度
	double height = 3;	// 矩形的高度
	int classId() override {	// 重写基类的纯虚函数，返回类的ID
		return 2;	// 矩形的类ID为2
	}
public:
	Rectangle(double price) : width(3), height(3) { this->price = price; }	// 构造函数，初始化宽度和高度
	double getPerimeter() override {	// 重写基类的纯虚函数，计算矩形的周长
		return 2 * (width + height);	// 周长公式：P = 2(w + h)
	}
	double getWidth() const {	// 获取矩形的宽度
		return width;
	}
	double getHeight() const {	// 获取矩形的高度
		return height;
	}
};
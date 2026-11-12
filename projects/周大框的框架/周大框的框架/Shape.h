#pragma once
#include "Array.h"
using namespace std;

class Shape {
private:
	Array<double> x;
	virtual int classId() = 0;	// 获取类的ID的纯虚函数
public:
	double price = 0;	// 图形的价格
	virtual double getPerimeter() = 0;	// 计算周长的纯虚函数
	double getPrice() const { return price; } // 获取图形的价格
	void setPrice(double p) { price = p; } // 设置图形的价格
};
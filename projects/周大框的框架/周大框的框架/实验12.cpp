// 周大框的框架.cpp : 此文件包含 "main" 函数。程序执行将在此处开始并结束。
//

#include <iostream>
#include <iomanip>
#include <fstream>
#include <exception>
#include <sstream> 
#include "Array.h"
#include "Shape.h"
#include "Circle.h"
#include "Rectangle.h"
#include "RightTriangle.h"
#include "Square.h"
using namespace std;

Array<Shape*> shapes(0);	

void sortShapes();
void printShapes();

class FunctionException : public exception {
public:
	FunctionException(const string& what_arg) : what_arg(what_arg) {}
	const char* what() const {
		return what_arg.c_str();
	}
private:
	string what_arg;
};
int func() {
	ifstream fileStream("Shapes.txt");
	if(fileStream) {
		string line;
		int classId;
		while (getline(fileStream, line)) { // 从文本文件中读入1行 
			istringstream strStream(line);
			strStream >> classId;
			string str1, str2;
			double unitPrice;
			strStream >> str1 >> str2 >> unitPrice;
			// 每行的样式: 
			// 1. Circle, 4.0 
			// 语句执行之后，str1的值是".", str2的值是"Circle,", unitPrice的值是4.0
			int i = shapes.getSize();	
			shapes.resize(i + 1);	
			switch (classId) {
			case 1: {
				shapes[i] = new Circle(unitPrice);
				ofstream os("Circle.dat", ios_base::out | ios_base::binary);
				string buf = string("1   ") + "Circle   " + to_string((int)shapes[i]->getPerimeter()) + "   " + to_string((int)unitPrice);
				os.write(buf.c_str(), buf.size());
				break;
			}
			case 2: {
				shapes[i] = new Rectangle(unitPrice);
				ofstream os2("Rectangle.dat", ios_base::out | ios_base::binary);
				string buf2 = string("2   ") + "Rectangle   " + to_string((int)shapes[i]->getPerimeter()) + "   " + to_string((int)unitPrice);
				os2.write(buf2.c_str(), buf2.size());
				break;
			}
			case 3: {
				shapes[i] = new RightTriangle(unitPrice);
				ofstream os3("RightTriangle.dat", ios_base::out | ios_base::binary);
				string buf3 = string("3   ") + "RightTriangle   " + to_string((int)shapes[i]->getPerimeter()) + "   " + to_string((int)unitPrice);
				os3.write(buf3.c_str(), buf3.size());
				break;
			}
			case 4: {
				shapes[i] = new Square(unitPrice);
				ofstream os4("Square.dat", ios_base::out | ios_base::binary);
				string buf4 = string("4   ") + "Square   " + to_string((int)shapes[i]->getPerimeter()) + "   " + to_string((int)unitPrice);
				os4.write(buf4.c_str(), buf4.size());
				break;
			}
			}

		}
		sortShapes();
		printShapes();
		cout << endl;
		ifstream is("Circle.dat", ios_base::in | ios_base::binary);
		string line1;
		while (getline(is, line1)) {}
		cout << "圆: " << line1 << endl;
		is.close();
		ifstream is2("Rectangle.dat", ios_base::in | ios_base::binary);
		string line2;
		while (getline(is2, line2)) {}
		cout << "矩形: " << line2 << endl;
		is2.close();
		ifstream is3("RightTriangle.dat", ios_base::in | ios_base::binary);
		string line3;
		while (getline(is3, line3)) {}
		cout << "三角形: " << line3 << endl;
		is3.close();
		ifstream is4("Square.dat", ios_base::in | ios_base::binary);
		string line4;
		while (getline(is4, line4)) {}
		cout << "正方形: " << line4 << endl;
		is4.close();
	}
	else {
		cout << "Throw Exception in func()" << endl;
		throw FunctionException("function exception thrown by func()");
	}
	
	fileStream.close();
	return 0;
};

bool operator<(Shape& s1, Shape& s2) {
	return s1.getPrice() < s2.getPrice();
}

void sortShapes() {
	int n = shapes.getSize();
	for (int i = 0; i < n - 1; i++) {
		for (int j = 0; j < n - 1 - i; j++) {
			if (*shapes[j] < *shapes[j + 1]) {	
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
			cout << "圆，半径" << dynamic_cast<Circle*>(shapes[i])->getradius() << ",周长：" << fixed << setprecision(2) << shapes[i]->getPerimeter() << ",单价：" << shapes[i]->getPrice() << endl;
		}
		else if (dynamic_cast<Rectangle*>(shapes[i]) != nullptr) {	// 判断当前Shape对象是否为Rectangle类型
			cout << "矩形，宽度" << dynamic_cast<Rectangle*>(shapes[i])->getWidth() << "，高度" << dynamic_cast<Rectangle*>(shapes[i])->getHeight() << ",周长：" << fixed << setprecision(2) << shapes[i]->getPerimeter() << ",单价：" << shapes[i]->getPrice() << endl;
		}
		else if (dynamic_cast<RightTriangle*>(shapes[i]) != nullptr) {	// 判断当前Shape对象是否为RightTriangle类型
			cout << "三角形，直角边" << dynamic_cast<RightTriangle*>(shapes[i])->getSideA() << "，直角边" << dynamic_cast<RightTriangle*>(shapes[i])->getSideB() << ",周长：" << fixed << setprecision(2) << shapes[i]->getPerimeter() << ",单价：" << shapes[i]->getPrice() << endl;
		}
		else {
			cout << "正方形，边长" << dynamic_cast<Square*>(shapes[i])->getSide() << ",周长：" << fixed << setprecision(2) << shapes[i]->getPerimeter() << ",单价：" << shapes[i]->getPrice() << endl;
		}
	}
}

int main() {
	cout << "In main function" << endl;
	try {
		func();
	}
	catch (FunctionException& e) {
		cout << "Caught a function exception: " << e.what() << endl;
	}
	catch (logic_error& e) {
		cout << "Caught a logic_error: " << e.what() << endl;
	}
	cout << "Resume the execution of main()" << endl << endl;
	return 0;
}


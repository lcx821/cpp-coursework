#include <iostream>
#include <cmath>
using namespace std;

class Point {
public:
	// 默认构造函数，默认值为左上角坐标(0, 0) 
	Point(int xx = 0, int yy = 0);
	void setX(int xx);
	int getX();
	void setY(int yy);
	int getY();
	void print() {
		cout << "(" << x << ", " << y << ")";
	};
	void moveRight(int offset);
	void moveDown(int offset);
	double distanceTo();
private:
	int x;
	int y;
};

void Point::setX(int xx) {
	x = xx;
}

void Point::setY(int yy) {
	y = yy;
}

int Point::getX() {
	return x;
}

int Point::getY() {
	return y;
}

void Point::moveRight(int offset) {
	x += offset;
}

void Point::moveDown(int offset) {
	y += offset;
}

double Point::distanceTo() {
	return sqrt(x * x + y * y);
}

Point::Point(int xx, int yy): x(xx), y(yy) {
}

bool operator> (Point p1, Point p2) {
	return p1.distanceTo() > p2.distanceTo();
}

void main() {
	int xx, yy;
	cout << "Please input a point: ";
	cin >> xx >> yy;
	Point p1(xx, yy);
	cout << "Point p1: ";
	p1.print();
	cout << endl;
	// 生成点对象p1 
	Point p2(xx * 2, yy * 2); //生成点对象p2 
	cout << "Point p2: ";
	p2.print();
	cout << endl;
	p1.moveRight(10);
	cout << "After moving right, p1: ";
	p1.print();
	cout << endl;
	p2.moveDown(-10);
	// 位移量为负数，表示向上移动 
	cout << "After moving down, p2: ";
	p2.print();
	cout << endl;
	cout << '\n';
	if(p1 > p2) {
		p1.print();
		cout << " is farther from the origin than ";
		p2.print();
		cout << '.' << endl;
	} else {
		p2.print();
		cout << " is farther from the origin than ";
		p1.print();
		cout << '.' << endl;
	}
}
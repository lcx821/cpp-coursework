// 模拟画图功能.cpp : 此文件包含 "main" 函数。程序执行将在此处开始并结束。
//

#include <iostream>
using namespace std;

struct Point
{
    int x;
    int y;
};

void displayMenu() {
	cout << "******************************\n";
	cout << "   1.Circle(圆)\n";
	cout << "   2.Rectangle(长方形)\n";
	cout << "   0.Exit(退出)\n";
    cout << "******************************\n";
    cout << "Please select the shape:";
}

void getTwoPoints(struct Point* startP, struct Point* endP) {
    cout << "Please input the coordinate (x, y) of the start point: ";
	cin >> startP->x >> startP->y;
	cout << "Please input the coordinate (x, y) of the end point: ";
	cin >> endP->x >> endP->y;
    if(endP->x <= startP->x || endP->y <= startP->y) {
        cout << "Error Input! Please input again!\n";
        getTwoPoints(startP, endP);
	}
}

void printPoint(const struct Point* p) {

}

void drawCircle(struct Point* startPoint, struct Point* endPoint) {
    if (endPoint->x - startPoint->x == endPoint->y - startPoint->y) {
		int radius = (endPoint->x - startPoint->x) / 2;
		Point center;
		center.x = startPoint->x + radius;
		center.y = startPoint->y + radius;
		cout << "Draw a circle at center (" << center.x << ", " << center.y << ") with radius " << radius << "\n";
    }
    else {
        cout << "Not a circle, Select again\n";
    }
}

void drawRectangle(struct Point* startPoint, struct Point* endPoint) {
	int width = endPoint->x - startPoint->x;
	int height = endPoint->y - startPoint->y;
	cout << "Draw a rectangle at topleft (" << startPoint->x << ", " << startPoint->y << "), whose width is" << width << " and height is" << height << "\n";
}

int main(){
	int choice = 1;

    Point startPoint;
    Point endPoint;

    while (choice) {
        displayMenu();
		cin >> choice;

        switch (choice) {
        case 1:
			getTwoPoints(&startPoint, &endPoint);
            drawCircle(&startPoint, &endPoint);
			break;
		case 2:
            getTwoPoints(&startPoint, &endPoint);
			drawRectangle(&startPoint, &endPoint);
			break;
        case 0:
            cout << "Good Bye!\n";
			break;
        default:
            cout << "Error Input! Please select again!\n";
            break;
        }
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

// WeatherForecast.cpp : 此文件包含 "main" 函数。程序执行将在此处开始并结束。
//

#include <iostream>
#include <iomanip>
using namespace std;


int inputTemps(int temp[], int n) {
    cout << "Please input the tempratures:" << endl;
    for(int i = 0; i < n; i++) {
        cin >> temp[i];
	}
    return 0;
}

void displayTemps(int temp[], int n) {
    cout << left << "显示柱状图如下：" << endl;
    for (int i = 0; i < n; i++) {
        cout << setw(4) << i+1;
        for(int j = 0; j < temp[i]; j++) {
            cout << "*";
		}
        cout << endl;
    }
    cout << endl;
}

void displayPeaks(int temp[], int n) {
    cout << "显示峰值如下：" << endl;
    for (int i = 1; i < n - 1; i++) {
        if (temp[i - 1] < temp[i] && temp[i + 1] < temp[i]) {
            cout << "Max at day " << i + 1 << " is " << temp[i] << endl;
        }
    }
    cout << endl;
}

void displayFlat(int temp[], int n) {
    cout << left << "显示崮的长度如下" << endl;
    int longest = 1;
    int current = 1;
    for (int i = 1; i < n; i++) {
        if(temp[i] == temp[i-1]) {
            current++;
        } else {
            longest = max(longest, current);
            current = 1;
		}
    }
    cout << "The length of longest flat is " << longest << endl;
}


int main(){
	//int temp[15] = { 11, 12, 13, 11, 11, 11, 11, 10, 9, 13, 13, 11, 16, 14, 15 };
    int temp[15];
    inputTemps(temp, 15);
    displayTemps(temp, 15);
    displayPeaks(temp, 15);
    displayFlat(temp, 15);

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

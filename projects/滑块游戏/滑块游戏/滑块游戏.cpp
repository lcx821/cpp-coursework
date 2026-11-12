// 滑块游戏.cpp : 此文件包含 "main" 函数。程序执行将在此处开始并结束。
//

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;

int main(){
    int t;
    cin >> t;
	vector<string> inputstr(t);
	vector<int> num(t);
    for(int i = 0;i < t; i++) {
        cin >> num[i];
        cin >> inputstr[i];
    }
    for (int i = 0; i < t; i++) {
        cout << "结果_" << i + 1 << endl;
        int Bcount = 0, Wcount = 0;
        for(char c : inputstr[i]) {
            if(c == 'B') Bcount++;
            else Wcount++;
            if (Wcount == num[i]) break;
		}
        if (Bcount) {
            vector<string> nxt_str;
            int lis = 0;
            for (char temp : inputstr[i]) {
                if (temp == 'E') break;
                else lis++;
            }
            string str_temp = inputstr[i];
            for (int j = lis - 3; j <= lis + 3; j++) {
                if (j == lis||j < 0 || j >= inputstr[i].size()) continue;
                str_temp[lis] = str_temp[j];
                str_temp[j] = 'E';
                nxt_str.push_back(str_temp);
                str_temp = inputstr[i];
            }
            sort(nxt_str.begin(), nxt_str.end());
            for (auto ans : nxt_str) {
                cout << ans << endl;
            }
        }
        else cout << "目标格局" << endl;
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

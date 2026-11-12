// 计算所得税.cpp : 此文件包含 "main" 函数。程序执行将在此处开始并结束。
//

#include <iostream>
#include <iomanip>
using namespace std;

struct Rule {
    int startline;
    double rate;
};

Rule rules[50] = { 0,0 };

void inputRules(struct Rule rules[], int n) {
    for (int i = 1; i <= n; i++) {
        cout << "请输入第" << i << "条规则：";
        cin >> rules[i].startline >> rules[i].rate;
    }
}

double computeTax(struct Rule rules[], int n, int income) {
    double tax = 0;
    for (int i = 0; i < n; i++) {
        if (income >= rules[i].startline && income < rules[i + 1].startline) {
            tax += (income - rules[i].startline) * rules[i].rate / 100;
            break;
        }
        else {
            tax += (rules[i + 1].startline - rules[i].startline) * rules[i].rate / 100;
        }
    }
    if(income >= rules[n].startline) tax += (income - rules[n].startline) * rules[n].rate / 100;
    return tax;
}
int main()
{
    cout << "请输入规则的条数：";
    int n;
    cin >> n;
    inputRules(rules, n);
    cout << "纳税规则如下：" << endl;
    cout << left << setw(14) << "纳税线" << setw(14) << "税率" << endl;
    cout << right;
    for (int i = 1; i <= n; i++) {
        cout << setw(6) << rules[i].startline << setw(12) << rules[i].rate << endl;
    }
    int income = 0;
    cout << left << "请输入您的收入：";
    cin >> income;
    while (income != -1) {
        double tax = computeTax(rules, n, income);
        cout << "您的收入是：" << income << ",应缴所得税：";
        cout << fixed << setprecision(2) << tax << "元。" << endl;
        cout << left << "请输入您的收入：";
        cin >> income;
    }
    cout << "再见" << endl;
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

// 模拟银行账户管理程序.cpp : 此文件包含 "main" 函数。程序执行将在此处开始并结束。
//

#include <iostream>
#include <iomanip>
#include "CheckingAccount.h"
#include "Account.h"
#include "SavingsAccount.h"
using namespace std;

int main() {
	Account* accounts[3];
	accounts[0] = new SavingsAccount(100, 3);   //余额100元，利息3% 
	accounts[1] = new CheckingAccount(100, 5);  //余额100元，交易费5元 
	accounts[2] = new CheckingAccount(50, 5);   //余额50元，交易费5元 
	for (int i = 0; i < 3; i++) {
		cout << "第" << i + 1 << "次循环的结果：" << endl;
		accounts[i]->debit(200);   //借款200元 
		accounts[i]->debit(40);
		accounts[i]->credit(50);   //存款50元 
		accounts[i]->debit(49);
		accounts[i]->debit(43);
		accounts[i]->credit(1);
		//将Account指针强制转换为SavingAccount指针 
		SavingsAccount* derivedPtr =
			dynamic_cast<SavingsAccount*>(accounts[i]);
		if (derivedPtr != NULL)   //如果类型兼容，转换成功 
			derivedPtr->credit(derivedPtr->calculateInterest());
		cout << fixed << setprecision(2);   //使用定点数格式，2位小数部分 
		cout << "账户的余额为：" << accounts[i]->getBalance() << endl;
	}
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

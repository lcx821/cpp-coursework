#pragma once
#include <iostream>

class Account
{
private:
	double balance; // 账户余额
public:
	Account();
	Account(double initialBalance);
	virtual void credit(double amount); // 存款函数
	virtual bool debit(double amount); // 取款函数
	double getBalance() const; // 获取账户余额函数
	virtual ~Account() = default;
};
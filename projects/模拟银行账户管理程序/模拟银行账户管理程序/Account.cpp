#include "Account.h"
#include <iostream>

Account::Account() : balance(0.0) {} // 初始化账户余额为0
Account::Account(double initialBalance) : balance(initialBalance) {}

void Account::credit(double amount)
{
	if (amount > 0) {
		balance += amount; // 存款增加账户余额
	} else {
		std::cout << "存款金额必须为正数！" << std::endl;
	}
}

bool Account::debit(double amount)
{
	if (amount > 0) {
		if (amount <= balance) {
			balance -= amount; // 取款减少账户余额
			return true;
		} else {
			std::cout << "Debit amount exceeded account balance" << std::endl;
			return false;
		}
	} else {
		std::cout << "取款金额必须为正数！" << std::endl;
		return false;
	}
}

double Account::getBalance() const
{
	return balance;
}
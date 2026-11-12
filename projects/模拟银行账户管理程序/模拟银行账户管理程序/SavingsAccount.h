#pragma once
#include "Account.h"

class SavingsAccount : public Account {
private:
	double interestRate; // 利率
public:
	SavingsAccount(double initialBalance, double rate); // 构造函数，初始化余额和利率
	double calculateInterest() const; // 计算利息函数
};


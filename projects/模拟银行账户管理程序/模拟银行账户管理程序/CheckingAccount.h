#pragma once
#include "Account.h"

class CheckingAccount : public Account {
private:
	double transactionFee; // 交易费用
public:
	CheckingAccount(double initialBalance, double fee); // 构造函数，初始化余额和交易费用
	void credit(double amount) override; // 重写存款函数，扣除交易费用
	bool debit(double amount) override; // 重写取款函数，扣除交易费用
};
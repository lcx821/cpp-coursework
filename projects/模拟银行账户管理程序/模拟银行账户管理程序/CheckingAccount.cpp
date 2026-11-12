#include "CheckingAccount.h"
#include <iostream>

CheckingAccount::CheckingAccount(double initialBalance, double fee)
	: Account(initialBalance), transactionFee(fee) {
	//credit(); // 初始化余额
}

void CheckingAccount::credit(double amount) {
	if (amount <= 0) {
		std::cout << "存款金额必须为正数！" << std::endl;
		return;
	}
	// 先尝试扣除手续费
	if (getBalance() >= transactionFee) {
		Account::debit(transactionFee); // 扣除手续费
		Account::credit(amount);        // 存入实际金额
	}
	else {
		std::cout << "Transaction fee exceeded account balance while crediting" << std::endl;
	}
	return;
}

//void CheckingAccount::credit(double amount) {
//	Account::credit(amount - transactionFee); // 扣除交易费用后存款
//	if (amount < transactionFee) {
//		std::cout << "Transaction fee exceeded account balance while crediting";
//		
//	}else Account::debit(amount - transactionFee);
//	return;
//}

bool CheckingAccount::debit(double amount) {
	if (!Account::debit(amount + transactionFee)) {
		std::cout << "Transaction fee exceeded account balance while debiting" << std::endl;
		//Account::credit(amount + transactionFee);
		return false;
	}
	else return true;
}
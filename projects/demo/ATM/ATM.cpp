#include <iostream>
#include <string>
using namespace std;

bool verification(string password) {
	string correctPassword = "1234";
	if (password == correctPassword) {
		return true;
	}
	else {
		return false;
	}
}

void dep(int* balance) {
	int amount;
	cout << "Please enter the amount to deposit: ";
	cin >> amount;
	*balance += amount;
	return;
}

void withdraw(int* balance) {
	int amount;
	cout << "Please enter the amount to withdraw: ";
	cin >> amount;
	*balance -= amount;
	return;
}

int main() {
	int balance = 1000;
	string inputpassword;
	cout << "Welcome to the ATM!" << endl;
	cout << "Please enter your password: ";
	cin >> inputpassword;
	while (verification(inputpassword) == false) {
		cout << "Incorrect password. Please try again: ";
		cin >> inputpassword;
	}
	cout << "Password verified successfully!" << endl;
	cout << "Please select an option: " << endl;
	cout << "1. Deposit" << endl;
	cout << "2. Withdraw" << endl;
	int option;
	cin >> option;
	if (option == 1) dep(&balance);
	else if (option == 2) withdraw(&balance);
	else cout << "Invalid option selected." << endl;
	cout << "Your current balance is: " << balance << "yuan" << endl;
	cout << "Your bank card has been logged out.Thank you for using our ATM!" << endl;
	return 0;
}

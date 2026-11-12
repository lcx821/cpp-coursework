#include <iostream>
#include <cmath>
using namespace std;

bool isPrime(int n) {
	if (n <= 1) return false;
	int sqrtn = sqrt(n);
	for (int i = 2; i <= sqrtn; i++) {
		if (n % i == 0) return false;
	}
	return true;
}

int main_1() {
	int value;
	cin >> value;
	if (isPrime(value)) {
		cout << value << " is a prime number." << endl;
	}
	else {
		cout << value << " is not a prime number." << endl;
	}
	return 0;
}
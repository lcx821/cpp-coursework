#include <iostream>
#include <string>
using namespace std;

int main_2() {
	string num;
	cin >> num;
	int sum = 0;
	for (char ch : num) {
		sum += ch - '0';
	}
	cout << sum << endl;
	return 0;
}
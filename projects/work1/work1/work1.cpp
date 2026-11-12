#include <iostream>
#include <iomanip>
using namespace std;

int main() {
	for (int ans = 0; ans <= 9; ans++) {
		if (ans) cout << ans << endl;
		for (int i = 1; i <= 9; i++) {
			for (int j = 1; j <= 9; j++) {
				int temp = i * j;
				while (temp >= 10) {
					int num = 0;
					while (temp > 0) {
						num += temp % 10;
						temp /= 10;
					}
					temp = num;
				}
				if (ans == 0) {
					cout << right << setw(3) << temp;
					continue;
				}
				if (temp == ans) cout << right << setw(3) << '*';
				else cout << right << setw(3) << ' ';
			}
			cout << endl;
		}
		cout << endl;
	}
	return 0;
}
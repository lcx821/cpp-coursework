#include <iostream>
#include <vector>
using namespace std;

int main() {
	vector<vector<int> > input;
	int n;
	cin >> n;
	int count = 0;
	vector<int> output;
	while (n) {
		vector<int> temp(n);
		int now = 0;
		int ans = 0;
		for (int i = 0; i < n; i++) {
			//int next;
			cin >> temp[i];
			int dis = temp[i] - now;
			now = temp[i];
			if (dis > 0) {
				ans += dis * 6;
			}
			else {
				dis *= -1;
				ans += dis * 4;
			}
		}
		ans += n * 5;
		output.push_back(ans);
		input.push_back(temp);
		count++;
		cin >> n;
		if (n == 0) break;
	}
	for (int i = 0; i < count; i++) {
		int now = 0;
		cout << output[i] << " (";
		for (int j = 0; j < input[i].size();j++) {
			int temp = input[i][j];
			int dis = temp - now;
			now = temp;
			if (dis > 0) {
				cout << "6 * " << dis << " + 5";
			} else {
				cout << "4 * " << -dis << " + 5";
			}
			if(j == input[i].size()-1) cout<< ")\n";
			else cout << " + ";
		}
	}
	return 0;
}
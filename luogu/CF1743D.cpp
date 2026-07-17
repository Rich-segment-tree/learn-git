#include <bits/stdc++.h>
using namespace std;
int main() {
	int n;
	cin >> n;
	string s;
	cin >> s;
	int sum0 = -1, sum1 = -1;
	bool flag = false;
	for (int i = 0; i < s.length(); i++) {
		if (s[i] == '1') {
			sum1 = i;
			flag = true;
		}
		if (flag && s[i] == '0') {
			sum0 = i;
			break;
		}
	}
	if (sum1 == -1) {
		cout << 0;
		return 0;
	}
	int len = n - sum0 + 1;
	string ans = s;
	for (int i = 0; i < sum0; i++) {
		for (int j = i + len - 1; j < n; j++) {
			string t = s;
			for (int k = n - len + 1, l = i; l <= j; l++, k++)
				if (s[l] == '1') t[k] = '1';
			ans = max(ans, t);
		}
	}
	flag = false;
	for (int i = 0; i < n; i++) {
		if (ans[i] != '0') flag = true;
		if (flag) cout << ans[i];
	}
	return 0;
}

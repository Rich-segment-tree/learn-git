#include<bits/stdc++.h>
using std::cin; using std::cout;

const int MAXN = 1e3 + 10;
int n;
char s[MAXN];
int dp[MAXN][MAXN];
int main() {
	cin >> n >> (s + 1);
	for (int i = 1; i <= n; ++i) dp[i][i] = 1;
	for (int len = 2; len <= n; ++len) {
		for (int l = 1; l + len - 1 <= n; ++l) {
			int r = l + len - 1;
			if (s[l] == s[r]) {
				dp[l][r] = dp[l + 1][r - 1] + 2;
			}
			else {
				dp[l][r] = std::max(dp[l + 1][r], dp[l][r - 1]);
			}
		}
	}
	cout << dp[1][n];
	return 0;
}

#include <bits/stdc++.h>
using std::cin; using std::cout;

const int MAXN = 110;
int n;
char s[MAXN];
int dp[MAXN][MAXN];
void Min(int &x, int y) { if (y < x) x = y; }
bool Check(int l, int r, int c) { // [l, r] 是否能用 c 做循环节
	for (int i = l + c; i <= r; i += c) {
		for (int j = 0; j < c; ++j) {
			if (s[i + j] != s[l + j])
				return false;
		}
	}
	return true;
}
int Digit(int x) {
	int res = 0;
	do { ++res; x /= 10; } while (x);
	return res;
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> (s + 1);
	n = strlen(s + 1);
	for (int len = 1; len <= n; ++len) {
		for (int l = 1; l + len - 1 <= n; ++l) {
			int r = l + len - 1;
			dp[l][r] = len;
			for (int x = l; x + 1 <= r; ++x)
				Min(dp[l][r], dp[l][x] + dp[x + 1][r]);
			for (int c = 1; c * c <= len; ++c) {
				if (len % c) continue;
				int k = len / c;
				if (Check(l, r, c))
					Min(dp[l][r], Digit(k) + 2 + dp[l][l + c - 1]);
				if (c != k && Check(l, r, k))
					Min(dp[l][r], Digit(c) + 2 + dp[l][l + k - 1]);
			}
		}
	}
	cout << dp[1][n];
	return 0;
}

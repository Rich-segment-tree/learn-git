#include <bits/stdc++.h>
using std::cin; using std::cout;

const int MAXN = 1e5 + 5, MAXC = 20, inf = 0x3f3f3f3f;
int c, n;
int dp[(1 << 18) + 1], num[MAXN];
char s[MAXC];
void Min(int &x, int y) { if (x > y) x = y; }
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> c >> n;
	for (int i = 0; i < (1 << c); ++i) dp[i] = inf;
	for (int i = 1; i <= n; ++i) {
		cin >> (s + 1);
		int val = 0;
		for (int j = 1; j <= c; ++j) {
			if (s[j] == 'G') val = val << 1 | 1;
			else val = val << 1;
		}
		dp[num[i] = val] = 0;
	}
	for (int i = 0; i < c; ++i) {
		for (int x = 0; x < (1 << c); ++x) {
			Min(dp[x ^ (1 << i)], dp[x] + 1);
		}
	}
	for (int i = 1; i <= n; ++i) {
		int x = ((1 << c) - 1) ^ num[i];
		cout << c - dp[x] << '\n';
	}
	return 0;
}

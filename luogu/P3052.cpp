#include <bits/stdc++.h>
using std::cin;
using std::cout;
using std::min;
using std::max;
using std::swap;

const int MAXN = 19;
int dp[MAXN][(1 << 18)];
int n, m, w[MAXN];
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m;
	memset(dp, 0x3f, sizeof dp);
	for (int i = 1; i <= n; ++i)
		cin >> w[i];
	for (int i = 1; i <= n; ++i) dp[1][1 << (i - 1)] = w[i];
	for (int i = 1; i <= n; ++i) {
		for (int s = 0; s < (1 << n); ++s) {
			if (dp[i][s] == 0x3f3f3f3f) continue;
			for (int k = 1; k <= n; ++k) {
				if (s & (1 << (k - 1))) continue;
				if (dp[i][s] + w[k] <= m)
					dp[i][s | (1 << (k - 1))] = min(dp[i][s | (1 << (k - 1))], dp[i][s] + w[k]);
				else
					dp[i + 1][s | (1 << (k - 1))] = min(dp[i][s | (1 << (k - 1))], w[k]);
			}
		}
	}
	for (int i = 0; i <= n; ++i) {
		if (dp[i][(1 << n) - 1] != 0x3f3f3f3f) {
			cout << i;
			break;
		}
	}
	return 0;
}

#include <bits/stdc++.h>
using ll = long long;
using std::cin;
using std::cout;
using std::max;
using std::min;
using std::swap;

const int MAXN = 10, MAXK = 82, MAXS = (1 << 9);
int n, k;
ll dp[MAXN][MAXK][MAXS];
ll ans;
int Count(int x) {
	int res = 0;
	for (; x; x -= (x & -x)) ++res;
	return res;
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> k;
	dp[0][0][0] = 1;
	for (int i = 1; i <= n; ++i) {
		for (int j = 0; j <= k; ++j) {
			for (int s = 0; s < (1 << n); ++s) {
				if (s & (s >> 1)) continue;
				if (s & (s << 1)) continue;
				int cnts = Count(s);
				if (cnts > j) continue;
				for (int t = 0; t < (1 << n); ++t) {
					if (t & (t << 1)) continue;
					if (t & (t >> 1)) continue;
					if (s & t) continue;
					if ((s >> 1) & t) continue;
					if ((s << 1) & t) continue;
					dp[i][j][s] += dp[i - 1][j - cnts][t];
				}
			}
		}
	}
	for (int s = 0; s < (1 << n); ++s)
		ans += dp[n][k][s];
	cout << ans;
	return 0;
}

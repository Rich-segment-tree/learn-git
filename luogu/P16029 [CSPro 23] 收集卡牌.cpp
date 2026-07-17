#include <bits/stdc++.h>
using std::cin; using std::cout;
const int MAXN = 17, MAXK = 6;
double dp[81][1 << 16];
double p[MAXN];
int Count(int x) { return __builtin_popcount(x); }
int n, k;
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	dp[0][0] = 1;
	cin >> n >> k;
	double ans = 0;
	for (int i = 0; i < n; ++i) cin >> p[i];
	for (int i = 0; i <= n * k; ++i) {
		for (int s = 0; s < (1 << n); ++s) {
			if ((n - Count(s)) * k <= i) {
				ans += dp[i][s] * (i + Count(s));
				continue;
			}
			for (int j = 0; j < n; ++j) {
				if ((s >> j) & 1) {
					dp[i + 1][s] += dp[i][s] * p[j];
				}
				else {
					dp[i][s | (1 << j)] += dp[i][s] * p[j];
				}
			}
		}
	}
	cout << std::fixed << std::setprecision(10) << ans;
	return 0;
}

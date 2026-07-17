#include <bits/stdc++.h>
using std::cin; using std::cout;
using ll = long long;

const int MAXN = 4e4 + 10;
int n, m, s[MAXN], t[MAXN];
int a[MAXN], b[MAXN], c[MAXN];
ll dp[MAXN / 2][41][41];
void Dfs(int u) {
	if (s[u] == 0 && t[u] == 0) return;
	Dfs(s[u]), Dfs(t[u]);
	for (int j = 0; j <= 40; ++j) {
		for (int k = 0; k <= 40; ++k) {
			ll x, y, z, w;
			if (s[u] >= n) {
				x = (ll)c[s[u]] * (a[s[u]] + j + 1) * (b[s[u]] + k);
				y = (ll)c[s[u]] * (a[s[u]] + j) * (b[s[u]] + k);
			}
			else {
				x = dp[s[u]][j + 1][k];
				y = dp[s[u]][j][k];
			}
			if (t[u] >= n) {
				z = (ll)c[t[u]] * (a[t[u]] + j) * (b[t[u]] + k);
				w = (ll)c[t[u]] * (a[t[u]] + j) * (b[t[u]] + k + 1);
			}
			else {
				z = dp[t[u]][j][k];
				w = dp[t[u]][j][k + 1];
			}
//			dp[u][j][k] = std::min(
//				dp[s[u]][j + 1][k] + dp[t[u]][j][k],
//				dp[s[u]][j][k] + dp[t[u]][j][k + 1]);
			dp[u][j][k] = std::min(
				x + z,
				y + w);
		}
	}
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n; m = n + n - 1;
	for (int i = 1; i < n; ++i) {
		cin >> s[i] >> t[i];
		if (s[i] < 0) s[i] = -s[i] + n - 1;
		if (t[i] < 0) t[i] = -t[i] + n - 1;
	}
	for (int i = n; i <= m; ++i) {
		cin >> a[i] >> b[i] >> c[i];
//		for (int j = 0; j <= 40; ++j) {
//			for (int k = 0; k <= 40; ++k) {
//				dp[i][j][k] = (ll)c[i] * (a[i] + j) * (b[i] + k);
//			}
//		}
	}
	Dfs(1);
	cout << dp[1][0][0];
	return 0;
}

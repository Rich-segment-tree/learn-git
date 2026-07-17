#include <bits/stdc++.h>
using std::cin; using std::cout;
using ll = long long;

const int MAXN = 7e3 + 5, p = 998244353;
int n, x, y, k;
ll dp[MAXN][MAXN];

int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> x >> y >> k;
	int dis = std::min(abs(x - y), abs(n + x - y));
	dp[0][dis] = 1;
	for (int i = 1; i <= k; ++i) {
		for (int j = 1; j <= dis; ++j) {
			dp[i][j] = dp[i - 1][j] + dp[i - 1][j + 1] + dp[i - 1][j + 2];
			dp[i][j] %= p;
		}
	}
	ll ans = 0;
	for(int i = 1; i <= dis; ++i)
		ans = (ans + dp[k][i]) % p;
	cout << ans;
	return 0;
}

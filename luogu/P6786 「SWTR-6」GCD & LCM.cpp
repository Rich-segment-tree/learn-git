#include <bits/stdc++.h>
using std::cin; using std::cout;
using ll = long long;
const int MAXN = 3e5 + 10;
int n, a[MAXN];
ll b[MAXN], cnt, tot[MAXN];
ll dp[MAXN];
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n;
	for (int i = 1; i <= n; ++i) cin >> a[i];
	std::sort(a + 1, a + n + 1);
	for (int i = 1; i <= n; ++i) {
		if (a[i] == a[i - 1]) {
			++tot[cnt];
		}
		else {
			++cnt;
			b[cnt] = a[i];
			tot[cnt] = 1;
		}
	}
	ll ans = 0;
	for (int i = 1; i <= cnt; ++i) dp[i] = tot[i] * b[i], ans = std::max(ans, dp[i]);
	for (int i = 1; i <= cnt; ++i) {
		if (b[i] % 3 != 0) continue;
		int val = b[i] / 3 * 2;
		int pos = std::lower_bound(b + 1, b + cnt + 1, val) - b;
		if (1 <= pos && pos <= n && b[pos] == val)
			dp[i] += dp[pos];
	}
	for (int i = 1; i <= cnt; ++i) ans = std::max(ans, dp[i]);
	cout << ans;
	return 0;
}

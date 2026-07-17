#include <bits/stdc++.h>
using std::cin; using std::cout;

const int MAXN = 2e3 + 5;
int n, p, q;
std::vector<int> a;
int dp[MAXN][MAXN];
int addw[MAXN], add2w[MAXN];
void Min(int &x, int y) { if (x > y) x = y; }
bool Check(int w) {
	memset(dp, 0x3f, sizeof dp);
	memset(addw, 0, sizeof addw);
	memset(add2w, 0, sizeof add2w);
	for (int i = 0; i < n; ++i) {
		addw[i] = std::upper_bound(a.begin(), a.end(), a[i] + w - 1) - a.begin();
		add2w[i] = std::upper_bound(a.begin(), a.end(), a[i] + 2 * w - 1) - a.begin();
	}
	dp[0][0] = 0;
	for (int i = 0; i < n; ++i) {
		for (int j = 0; j <= p; ++j) { // j 个小型的
			Min(dp[addw[i]][j + 1], dp[i][j]);
			Min(dp[add2w[i]][j], dp[i][j] + 1);
		}
	}
	for (int i = 0; i <= p; ++i)
		if (dp[n][i] <= q) return true;
	return false;
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> p >> q;
	for (int i = 1; i <= n; ++i) {
		int x; cin >> x;
		a.emplace_back(x);
	}
	std::sort(a.begin(), a.end());
	if (p + q >= n) { cout << 1; return 0; }
	int l = 0, r = 1e9, ans;
	while (l <= r) {
		int mid = (l + r) >> 1;
		if (Check(mid)) {
			ans = mid;
			r = mid - 1;
		}
		else {
			l = mid + 1;
		}
	}
	cout << ans;
	return 0;
}

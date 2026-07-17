#include <bits/stdc++.h>
using std::cin; using std::cout;
using ll = long long;
const int MAXN = 2e5 + 5;
int n, a, b, c;
char s[MAXN];
ll dp[MAXN][4];
int Get(char ch) {
	if (ch == 'R') return 1;
	else if (ch == 'G') return 2;
	else if (ch == 'B') return 3;
	else return 0;
}
ll ans;
void Min(ll &x, ll y) { if (x > y) x = y; }
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> (s + 1) >> a >> b >> c;
	ans = (ll)n * std::min(a, b);
	memset(dp, 0x3f, sizeof dp);
	dp[0][0] = 0;
	for (int i = 1; i <= n; ++i) {
		Min(dp[i][0], dp[i - 1][0] + a);
		Min(dp[i][1], std::min(dp[i - 1][0], dp[i - 1][3]) + c * (s[i] != 'R'));
		Min(dp[i][2], dp[i - 1][1] + c * (s[i] != 'G'));
		Min(dp[i][3], dp[i - 1][2] + c * (s[i] != 'B'));
		ans = std::min(ans, std::min(dp[i][0], dp[i][3]) + (ll)(n - i) * b);
	}
	cout << ans;
	return 0;
}

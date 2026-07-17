//花神的数论题
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define mem(a,b) memset(a, b, sizeof(a))
#define debug(x) cerr << #x << '=' << x << ' '
#define int ll
const int MOD = 10000007;
int n;
int a[60];
int dp[60][2][60][60];
int ans[60];
int qpow(int a, int b) {
	int res = 1;
	while (b) {
		if (b & 1) res = (res * a) % MOD;
		a = a * a % MOD;
		b >>= 1;
	}
	return res;
}
int dfs(int pos, int sum1, int limit, int d) {
	if (pos == 0) return sum1 == d;
	if (dp[pos][limit][sum1][d] != -1)
		return dp[pos][limit][sum1][d];
	int up = limit ? a[pos] : 1, ret = 0;
	for (int i = 0; i <= up; ++i)
		ret += dfs(pos - 1, sum1 + (i == 1), limit && (i == up), d);
	return dp[pos][limit][sum1][d] = ret;
}
int calc(int x) {
	int len = 0;
	while (x) a[++len] = x & 1, x >>= 1;
	for (int i = 1; i <= 50; ++i)
		mem(dp, -1), ans[i] = dfs(len, 0, 1, i);
	int res = 1;
	for (int i = 1; i <= 50; ++i)
		res = res * qpow(i, ans[i]) % MOD;
	return res;
}
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> n;
	cout << calc(n);
	return 0;
}



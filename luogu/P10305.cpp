//[SCOI2009] windy 数（加强版）
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define mem(a,b) memset(a,b,sizeof(a))
#define debug(x) cerr<<#x<<'='<<x<<' '
#define int ll
int x, y;
int a[30], dp[30][30][5][5];
int dfs(int n, int last, int lead, int limit) {
	if (n == 0) return 1;
	int ret = 0;
	if (dp[n][last][lead][limit] != -1) return dp[n][last][lead][limit]; //记忆化
	for (int i = 0; i <= 9; ++i) {
		if (!lead && i > a[n]) break;
		if (limit && abs(i - last) < 2) continue;
		ret += dfs(n - 1, i, lead | (i < a[n]), limit || i);
	}
	return dp[n][last][lead][limit] = ret;
}
int calc(int x) {
	memset(dp, -1, sizeof dp);
	int len = 0;
	while (x) a[++len] = x % 10, x /= 10;
	return dfs(len, 0, 0, 0);
}
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> x >> y;
	cout << calc(y) - calc(x - 1);
	return 0;
}
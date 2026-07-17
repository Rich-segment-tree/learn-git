//�ܸ���
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define mem(a,b) memset(a, b, sizeof(a))
#define debug(x) cerr << #x << '=' << x << ' '
#define int ll
int t, x, y;
int a[30];
int dp[30][30][3000];
int dfs(int pos, int o, int sum, int limit) {
	if (pos == 0) return sum == 0;
	if (sum < 0) return 0;
	if (!limit && dp[pos][o][sum] != -1)
		return dp[pos][o][sum];
	int up = limit ? a[pos] : 9, ret = 0;
	for (int i = 0; i <= up; ++i)
		ret += dfs(pos - 1, o, sum + (pos - o) * i, limit && (i == up));
	return !limit ? dp[pos][o][sum] = ret : ret;
}
int calc(int x) {
	int len = 0, sum = 0;
	while (x) a[++len] = x % 10, x /= 10;
	for (int i = 1; i <= len; ++i)
		sum += dfs(len, i, 0, 1);
	return sum - (len - 1);
}
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> x >> y;
	mem(dp, -1);
	cout << calc(y) - calc(x - 1) << '\n';
	return 0;
}

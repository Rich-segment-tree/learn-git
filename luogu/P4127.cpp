//[AHOI2009] 同类分布
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define mem(a,b) memset(a,b,sizeof(a))
#define debug(x) cerr<<#x<<'='<<x<<' '
#define int ll
int x, y;
int a[30];
int dp[30][200][200];
int dfs(int pos, int mod, int yu, int sum, int limit) {
	if (pos == 0)
		return sum == mod && yu == 0;
	if (!limit && dp[pos][yu][sum] != -1) return dp[pos][yu][sum]; //记忆化
	int up = limit ? a[pos] : 9;
	int ret = 0;
	for (int i = 0; i <= up; i++) {
		ret += dfs(pos - 1, mod, (yu * 10 + i) % mod, sum + i, limit && i == up); //转移到下一位
	}
	return !limit ? dp[pos][yu][sum] = ret : ret;
}
int calc(int x) {
	memset(dp, -1, sizeof dp);
	int len = 0;
	while (x) a[++len] = x % 10, x /= 10;
	int res = 0;
	for (int i = 1; i <= 9 * len; ++i) {
		memset(dp, -1, sizeof dp);
		res += dfs(len, i, 0, 0, 1);
	}
	return res;
}
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> x >> y;
	cout << calc(y) - calc(x - 1);
	return 0;
}

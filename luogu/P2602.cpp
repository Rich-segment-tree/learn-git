//[ZJOI2010] Êý×Ö¼ÆÊý
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define mem(a,b) memset(a, b, sizeof(a))
#define debug(x) cerr << #x << '=' << x << ' '
#define int ll
const int N = 20;
int a[N], dp[N][N];
int x, y;
int dfs(int pos, int sum, int lead, int limit, int d) {
	if (pos == 0) return sum;
	if (!lead && !limit && dp[pos][sum] != -1)
		return dp[pos][sum];
	int up = limit ? a[pos] : 9, ret = 0;
	for (int i = 0; i <= up; ++i)
		ret += dfs(pos - 1, sum + ((!lead || i) && (i == d)), lead && (i == 0), limit && (i == up), d);
	return (!limit && !lead) ? dp[pos][sum] = ret : ret;
}
int calc(int x, int d) {
	int len = 0;
	while (x) a[++len] = x % 10, x /= 10;
	mem(dp, -1);
	return dfs(len, 0, 1, 1, d);
}
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> x >> y;
	for (int i = 0; i <= 9; ++i)
		cout << calc(y, i) - calc(x - 1, i) << ' ';
	return 0;
}



//SAC#1 - ÃÈÊý
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
#define mem(a,b) memset(a, b, sizeof(a))
#define debug(x) cerr << #x << '=' << x << ' '
#define int ll
const int N = 2000, MOD = 1e9 + 7;
string x, y;
int a[N];
int dp[N][20][20][2];
int dfs(int pos, int pre1, int pre2, bool limit, bool lead, bool have) {
	if (pos == 0) return have == true;
	if (!limit && !lead && dp[pos][pre1][pre2][have] != -1 && pre1 != -1 && pre2 != -1)
		return dp[pos][pre1][pre2][have] % MOD;
	int up = limit ? a[pos] : 9, res = 0;
	for (int i = 0; i <= up; ++i) {
		res += dfs(pos - 1, (lead && (i == 0)) ? -1 : i, lead ? -1 : pre1, limit && (i == up), lead && (i == 0), have || (!lead && (i == pre1)) || (!lead && (i == pre2)));
		res %= MOD;
	}
	return (!limit && !lead && pre1 != -1 && pre2 != -1) ? dp[pos][pre1][pre2][have] = res % MOD : res % MOD;
}
int calc(string x) {
	int len = 0;
	for (int i = 0; i < x.size(); ++i) {
		++len;
		a[len] = x[x.size() - i - 1] - '0';
	}
	return dfs(len, -1, -1, true, true, false);
}
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	mem(dp, -1);
	cin >> x >> y;
	string xx = x;
	int tmp = 1;
	while (xx[xx.size() - tmp] == '0') {
		xx[xx.size() - tmp] = '9';
		++tmp;
	}
	--xx[xx.size() - tmp];
	while (xx[0] == '0')
		xx.erase(xx.begin());
	cout << (calc(y) - calc(xx) + MOD) % MOD;
	return 0;
}

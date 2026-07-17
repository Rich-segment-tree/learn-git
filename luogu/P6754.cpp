//[BalticOI 2013 Day1] Palindrome-Free Numbers
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
#define mem(a,b) memset(a, b, sizeof(a))
#define debug(x) cerr << #x << '=' << x << ' '
#define int ll
const int N = 20;
int x, y;
int a[N];
int dp[N][N][N];
int dfs(int pos, int pre1, int pre2, bool limit, bool lead) {
	if (pos == 0) return 1;
	if (!limit && !lead && dp[pos][pre1][pre2] != -1)
		return dp[pos][pre1][pre2];
	int up = limit ? a[pos] : 9, res = 0;
	for (int i = 0; i <= up; ++i) {
		if (i == pre1 || i == pre2) continue;
		res += dfs(pos - 1, (!lead || i) ? i : 10, pre1, limit && (i == up), lead && (i == 0));
	}
	return (!limit && !lead) ? dp[pos][pre1][pre2] = res : res;
}
int calc(int x) {
	int len = 0;
	while (x) a[++len] = x % 10, x /= 10;
	mem(dp, -1);
	return dfs(len, 10, 10, true, true);
}
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> x >> y;
	cout << calc(y) - calc(x - 1);
	return 0;
}

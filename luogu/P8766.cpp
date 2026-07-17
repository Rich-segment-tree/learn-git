//[���ű� 2021 �� AB] �������
#include <bits/stdc++.h>
using std::cin;
using std::cout;
using std::ios;
using ll = long long;
#define Mem(a, b) memset(a, b, sizeof a)
const int MAXN = 40;
int t, n;
int num[MAXN];
ll dp[MAXN][2][2][2][2];
ll Dfs(int pos, bool a, bool b, bool c, bool limit) {
	if (pos == 0) return a && b && c;
	if (dp[pos][a][b][c][limit] != -1) return dp[pos][a][b][c][limit];
	int up = limit ? num[pos] : 1;
	ll res = 0;
	for (int i = 0; i <= up; ++i) {
		if (i == 0) {
			res += Dfs(pos - 1, a, b, c, limit && (i == up));
			if (b && c)
				res += Dfs(pos - 1, true, b, c, limit && (i == up));
		}
		if (i == 1) {
			res += Dfs(pos - 1, a, true, c, limit && (i == up));
			res += Dfs(pos - 1, a, b, true, limit && (i == up));
		}
	}
	return dp[pos][a][b][c][limit] = res;
}
int main() {
	ios::sync_with_stdio(false), cin.tie(nullptr);
	cin >> t;
	while (t--) {
		cin >> n;
		Mem(dp, -1);
		int len = 0;
		for (; n; n >>= 1)
			num[++len] = (n & 1);
		cout << Dfs(len, false, false, false, true) * 3 << '\n';
	}
	return 0;
}
#include <bits/stdc++.h>
using std::cin; using std::cout;
using ll = long long;
int a, b, k;

ll dp[31][2][2][2];
ll Dfs(int pos, bool lima, bool limb, bool limk) {
	if (pos < 0) return 1;
	if (dp[pos][lima][limb][limk] != -1)
		return dp[pos][lima][limb][limk];
	ll res = 0;
	int upa = lima ? ((a >> pos) & 1) : 1;
	int upb = limb ? ((b >> pos) & 1) : 1;
	int upk = limk ? ((k >> pos) & 1) : 1;
	for (int i = 0; i <= upa; ++i) {
		for (int j = 0; j <= upb; ++j) {
			if ((i & j) > upk) continue;
			res += Dfs(pos - 1, lima && i == upa, limb && j == upb, limk && (i & j) == upk);
		}
	}
	dp[pos][lima][limb][limk] = res;
	return res;
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	int t; cin >> t;
	for (int i = 1; i <= t; ++i) {
		cin >> a >> b >> k;
		--a, --b, --k;
		memset(dp, -1, sizeof dp);
		cout << "Case #" << i << ": " << Dfs(30, 1, 1, 1) << '\n';
	}
	return 0;
}

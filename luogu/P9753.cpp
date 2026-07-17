//[CSP-S 2023] ÏûÏûÀÖ
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(int i = (a); i >= (b); --i)
#define mem(a, b) memset(a, b, sizeof a)
#define debug(x) cerr << #x << '=' << x << ' '
#define FILE(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
#define int ll
const int N = 2e6 + 5;
int n, dp[N], a[N][30], to[N];
char s[N];
int ans;
signed main() {
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	cin >> n >> s + 1;
	rep(i, 1, n) {
		to[i] = i;
		int x = a[to[i - 1]][s[i] - 'a'];
		if (x) to[i] = to[x - 1], dp[i] = dp[x - 1] + 1;
		a[to[i]][s[i] - 'a'] = i; ans += dp[i];
	}
	cout << ans;
	return 0;
}

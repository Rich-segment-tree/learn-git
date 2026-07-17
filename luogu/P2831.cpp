//·ßÅ­µÄÐ¡Äñ
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ldb = long double;
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(int i = (a); i >= (b); --i)
#define il inline
#define mem(a, b) memset(a, b, sizeof a)
#define debug(x) cerr << #x << '=' << x << ' '
#define double ldb
#define bin(i) (1 << (i))
const double eps = 1e-12;
int dp[(1 << 18) + 10], st[400];
double x[20], y[20];
int t, n, m, cnt;
int main() {
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	cin >> t;
	while (t--) {
		mem(dp, 0x3f), mem(st, 0);
		mem(x, 0), mem(y, 0);
		cnt = 0;
		cin >> n >> m;
		dp[0] = 0;
		rep(i, 1, n) cin >> x[i] >> y[i];
		rep(i, 1, n) rep(j, i + 1, n) {
			if (x[i] != x[j]) {
				double aa = (y[i] - y[j] * x[i] / x[j]) / x[i] / (x[i] - x[j]);
				double bb = (y[i] * x[j] * x[j] / x[i] / x[i] - y[j]) / (x[j] * x[j] / x[i] - x[j]);
				if (aa < 0) {
					++cnt;
					rep(k, 1, n)
					if (fabs(aa * x[k] * x[k] + bb * x[k] - y[k]) < eps)
						st[cnt] |= bin(k - 1);
				}
			}
		}
		rep(k, 0, (1 << n) - 1) {
			rep(i, 1, cnt)
			dp[k | st[i]] = min(dp[k | st[i]], dp[k] + 1);
			rep(i, 1, n)
			dp[k | (1 << (i - 1))] = min(dp[k | (1 << (i - 1))], dp[k] + 1);
		}
		cout << dp[(1 << n) - 1] << '\n';
	}
	return 0;
}

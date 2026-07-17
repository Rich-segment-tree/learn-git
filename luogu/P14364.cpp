#include <bits/stdc++.h>
using ll = long long;
using std::cin;
using std::cout;
using std::min;
using std::max;

const int P = 998244353, MAXN = 502;
void ModAdd(int &x, ll y) { x += y; if (x >= P) x -= P; }
int n, m, c[MAXN];
int cnt[MAXN]; // cnt[j] 表示忍耐度为 j 的有几个人
int pre[MAXN]; // pre[j] 表示忍耐度 <= j 的有几个人
int fac[MAXN], C[MAXN][MAXN];
char s[MAXN];
void Init() {
	fac[0] = 1;
	for (int i = 1; i <= 501; ++i)
		fac[i] = 1ll * fac[i - 1] * i % P;
	for (int i = 0; i <= 501; ++i) {
		C[i][0] = C[i][i] = 1;
		for (int j = 1; j < i; ++j)
			C[i][j] = (C[i - 1][j] + C[i - 1][j - 1]) % P;
	}
	cin >> n >> m >> (s + 1);
	for (int i = 1; i <= n; ++i) {
		cin >> c[i];
		++cnt[c[i]];
	}
	for (int i = 0; i <= n; ++i)
		if (!i) pre[i] = cnt[i];
		else pre[i] = pre[i - 1] + cnt[i];
}
int dp[MAXN][MAXN][MAXN];
int ans;
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	Init();
	dp[0][0][0] = 1;
	for (int i = 0; i <= n; ++i) {
		for (int j = 0; j <= i; ++j) { // 有多少个人寄了
			if (!(j <= n - m)) continue;
			for (int k = 0; k <= i; ++k) { // 已选的 c > j 的人的个数
				if (s[i + 1] == '1')
					ModAdd(dp[i + 1][j][k + 1], dp[i][j][k]);
				else if (s[i + 1] == '0') {
					for (int l = 0; l <= min(cnt[j + 1], k + 1); ++l) {
						int res = 1ll * C[k + 1][l] * C[cnt[j + 1]][l] % P * fac[l] % P;
						ModAdd(dp[i + 1][j + 1][k + 1 - l], 1ll * dp[i][j][k] * res % P);
					}
				}
				for (int l = 0; l <= min(cnt[j + 1], k + 1); ++l) {
					int res = 1ll * (pre[j] - (i - k)) * C[k][l] % P * C[cnt[j + 1]][l] % P * fac[l] % P;
					ModAdd(dp[i + 1][j + 1][k - l], 1ll * dp[i][j][k] * res % P);
				}
			}
		}
	}
	for (int j = 0; j <= n - m; ++j) {
		int res = 1ll * dp[n][j][n - pre[j]] * fac[pre[n] - pre[j]] % P;
		ModAdd(ans, res);
	}
	cout << ans;
	return 0;
}

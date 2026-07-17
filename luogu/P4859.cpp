// 已经没有什么好害怕的了
#include <bits/stdc++.h>
using ll = long long;
using std::cin;
using std::cout;

const int P = 1e9 + 9;
void ModAdd(ll &x, ll y) { x += y; if (x >= P) x -= P; if (x < 0) x += P; }

const int MAXN = 2015;
int n, k;
ll a[MAXN], b[MAXN];
ll fac[MAXN], C[MAXN][MAXN];
void Init() {
	fac[0] = 1;
	for (int i = 1; i <= 2000; ++i) fac[i] = 1ll * fac[i - 1] * i % P;
	for (int i = 0; i <= 2000; ++i) {
		C[i][0] = C[i][i] = 1;
		for (int j = 1; j < i; ++j)
			C[i][j] = (C[i - 1][j - 1] + C[i - 1][j]) % P;
	}
}
ll r[MAXN]; // r[i] 表示 b 中比 a[i] 小的个数
ll dp[MAXN][MAXN];
ll g[MAXN];
ll f;
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> k;
	if ((n + k) & 1) {
		cout << 0;
		return 0;
	}
	Init();
	k = (n + k) >> 1;
	for (int i = 1; i <= n; ++i) cin >> a[i];
	for (int i = 1; i <= n; ++i) cin >> b[i];
	std::sort(a + 1, a + n + 1);
	std::sort(b + 1, b + n + 1);
	for (int i = 1, j = 0; i <= n; ++i) {
		while (j < n && b[j + 1] < a[i]) ++j;
		r[i] = j;
	}
	dp[0][0] = 1;
	for (int i = 1; i <= n; ++i) {
		dp[i][0] = dp[i - 1][0];
		for (int j = 1; j <= i; ++j) {
			dp[i][j] = dp[i - 1][j] + 1ll * std::max(r[i] - j + 1, 0ll) * dp[i - 1][j - 1] % P;
			dp[i][j] %= P;
		}
	}
	for (int i = 0; i <= n; ++i) g[i] = 1ll * dp[n][i] * fac[n - i] % P;
	for (int i = k; i <= n; ++i) {
		if ((i - k) & 1) ModAdd(f, -1ll * C[i][k] * g[i] % P);
		else ModAdd(f, 1ll * C[i][k] * g[i] % P);
	}
	cout << (f + P) % P << '\n';
	return 0;
}

#include <bits/stdc++.h>
using std::cin; using std::cout;
using ll = long long;

const int MAXN = 5e3 + 5, p = 998244353;
ll fac[MAXN], ifac[MAXN];
int n, m, k;
ll Qpow(ll a, ll b) {
	ll res = 1;
	for (; b; a = a * a % p, b >>= 1)
		if (b & 1) res = res * a % p;
	return res;
}
void Init() {
	fac[0] = 1;
	for (int i = 1; i < MAXN; ++i) fac[i] = fac[i - 1] * i % p;
	ifac[MAXN - 1] = Qpow(fac[MAXN - 1], p - 2);
	for  (int i = MAXN - 2; i >= 0; --i) ifac[i] = ifac[i + 1] * (i + 1) % p; 
}
ll C(int n, int m) {
	if (n < 0 || m < 0 || n < m) return 0;
	return fac[n] * ifac[m] % p * ifac[n - m] % p;
}
ll dp[MAXN][MAXN * 2];
ll inv;
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m >> k;
	Init();
	inv = Qpow(C(n + m, 5), p - 2);
	dp[0][n] = 1;
	for (int i = 1; i <= k; ++i) {
		for (int j = 0; j <= n + m; ++j) {
			if (dp[i - 1][j] == 0) continue;
			for (int w = 0; w <= 5; ++w) {
				int t;
				if (w <= 2) t = j - w;
				else t = j + 5 - w;
				dp[i][t] += dp[i - 1][j] * C(j, w) % p * C(n + m - j, 5 - w) % p * inv % p;
				dp[i][t] %= p;
			}
		}
	}
	cout << (dp[k][0] + dp[k][n + m]) % p;
	return 0;
}

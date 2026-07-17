#include <bits/stdc++.h>
using std::cin; using std::cout;
using ll = long long;

const int MAXN = 510, p = 1e9 + 7;
int Qpow(int a, int b) {
	int res = 1;
	for (; b; a = (ll)a * a % p, b >>= 1)
		if (b & 1) res = (ll)res * a % p;
	return res;
}
const int MAXFAC = MAXN;
int fac[MAXFAC], ifac[MAXFAC];
int nx[MAXN][MAXN * MAXN / 2];
void Init() {
	fac[0] = 1;
	for (int i = 1; i < MAXFAC; ++i) fac[i] = (ll)fac[i - 1] * i % p;
	ifac[MAXFAC - 1] = Qpow(fac[MAXFAC - 1], p - 2);
	for (int i = MAXFAC - 2; i >= 0; --i) ifac[i] = (ll)ifac[i + 1] * (i + 1) % p;

	nx[1][0] = nx[1][1] = 1;
	for (int i = 2; i < MAXN - 1; ++i) {
		nx[i][0] = nx[i - 1][0];
		for (int j = 1; j <= i * (i - 1) / 2; ++j) {
			nx[i][j] = nx[i - 1][j];
			if (j - i >= 0) nx[i][j] -= nx[i - 1][j - i];
			nx[i][j] = (nx[i][j] + p) % p;
		}
		for (int j = 1; j <= i * (i + 1) / 2; ++j) {
			nx[i][j] += nx[i][j - 1];
			nx[i][j] %= p;
		}
	}
}
int C(int n, int m) {
	if (n < 0 || m < 0 || n < m) return 0;
	return (ll)fac[n] * ifac[m] % p * ifac[n - m] % p;
}
int n, E;
int nixu(int len, int E) {
	if (E >= len * (len - 1) / 2) return nx[len][len * (len - 1) / 2];
	return nx[len][E];
}
void Solve() {
	cin >> n >> E;
	int ans = 0;
	for (int len = 1; len <= n; ++len) {
		int res = (ll)C(n, len) * fac[n - len] % p;
		res = (ll)res * res % p;
		ans += (ll)nixu(len, E) * res % p * (n - len + 1) % p;
		ans %= p;
	}
	cout << ans << '\n';
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	int t; cin >> t;
	Init();
	while (t--) Solve();
	return 0;
}

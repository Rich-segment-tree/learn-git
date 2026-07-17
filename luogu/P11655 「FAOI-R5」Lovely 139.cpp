#include <bits/stdc++.h>
#define rep(i, a, b) for (auto i = (a), _end_ = (b); (i <= _end_); ++i)
#define per(i, a, b) for (auto i = (a), _end_ = (b); (i >= _end_); --i)
using std::cin; using std::cout;
using ll = long long;

const int MAXN = 2e6 + 5, p = 1e9 + 7;
int Qpow(int a, int b) {
	int res = 1;
	for (; b; a = (ll)a * a % p, b >>= 1)
		if (b & 1) res = (ll)res * a % p;
	return res;
}
int fac[MAXN], ifac[MAXN];
void PreDo() {
	fac[0] = 1;
	for (int i = 1; i < MAXN; ++i) fac[i] = (ll)fac[i - 1] * i % p, ifac[i] = Qpow(fac[i], p - 2);
	ifac[0] = ifac[1];
}
int C(int n, int m) {
	if (n < 0 || m < 0 || n < m) return 0;
	return (ll)fac[n] * ifac[m] % p * ifac[n - m] % p;
}
int n, m;
void Solve() {
	cin >> n >> m;
	cout << (ll)(C(n + m, n) + (ll)(n + m - 1) * 2 % p * C(n + m - 2, n - 1) % p) % p << '\n';
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	PreDo();
	int t = 1;
	for (cin >> t; t--;) {
		Solve();
	}
	return 0;
}

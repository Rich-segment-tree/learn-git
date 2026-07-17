#include <bits/stdc++.h>
#define rep(i, a, b) for (auto i = (a), _end_ = (b); (i <= _end_); ++i)
#define per(i, a, b) for (auto i = (a), _end_ = (b); (i >= _end_); --i)
using std::cin; using std::cout;
using ll = long long;
const int MAXN = 1e7 + 5, p = 1e9 + 7;
int Qpow(int a, int b) {
	int res = 1;
	for (; b; a = (ll)a * a % p, b >>= 1)
		if (b & 1) res = (ll)res * a % p;
	return res; 
}
int fac[MAXN], ifac[MAXN];
void PreDo() {
	fac[0] = 1;
	for (int i = 1; i < MAXN; ++i) fac[i] = (ll)i * fac[i - 1] % p;
	ifac[MAXN - 1] = Qpow(fac[MAXN - 1], p - 2);
	for (int i = MAXN - 2; i >= 0; --i) ifac[i] = (ll)(i + 1) * ifac[i + 1] % p;
}
int C(int n, int m) {
	if (n < 0 || m < 0 || n < m) return 0;
	return (ll)fac[n] * ifac[m] % p * ifac[n - m] % p;
}
int l, r, n;
int k;
ll ans;
bool vis[MAXN];
void Solve() {
	cin >> l >> r; n = r - l + 1;
	for (int i = l; i <= r; ++i) {
		if (!vis[i]) {
			++k; 
			for (int j = i + i; j <= r; j += i)
				vis[j] = 1;
		}
	}
	for (int x = k; x <= n; ++x) {
		ans += (ll)C(x - 1, k - 1) * fac[k] % p * fac[n - k] % p * x % p;
		ans %= p;
	}
	cout << ans;
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	PreDo();
	int t = 1;
	for (/*cin >> t*/; t--;) {
		Solve();
	}
	return 0;
}

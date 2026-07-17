// BZOJ2839 集合计数
#include <bits/stdc++.h>
using ll = long long;
using std::cin;
using std::cout;

const int P = 1e9 + 7, MAXN = 1e6 + 5;
const int PhiP = 1000000006;
void ModAdd(int &x, ll y) { x += y; if (x >= P) x -= P; }
int n, k;
int fac[MAXN], invfac[MAXN];
int Qpow(ll a, ll b, ll P) {
	int res = 1;
	for (; b; a = 1ll * a * a % P, b >>= 1)
		if (b & 1) res = 1ll * res * a % P;
	return res;
}
void Init() {
	fac[0] = 1;
	for (int i = 1; i <= 1e6; ++i) fac[i] = 1ll * fac[i - 1] * i % P;
	invfac[1000000] = Qpow(fac[1000000], P - 2, P);
	for (int i = 1e6 - 1; i >= 0; --i)
		invfac[i] = 1ll * invfac[i + 1] * (i + 1) % P;
}
int C(int n, int m) {
	return 1ll * fac[n] * invfac[m] % P * invfac[n - m] % P;
}
ll ans;
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> k;
	Init();
	for (int i = k; i <= n; ++i) {
		int gi = 1ll * C(n, i) * (Qpow(2, Qpow(2, n - i, PhiP), P) - 1) % P;
		gi = (gi + P) % P;
		if ((i - k) % 2 == 0)
			ans += 1ll * C(i, k) * gi % P;
		else ans += -1ll * C(i, k) * gi % P;
		ans %= P;
	}
	cout << (ans + P) % P;
	return 0;
}

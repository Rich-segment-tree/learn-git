//³µµÄ·ÅÖÃ
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef const int cint;
#define mem(a,b) memset(a, b, sizeof(a))
#define debug(x) cerr << #x << '=' << x << ' '
#define int ll
cint N = 1e6 + 10, MOD = 1e5 + 3;
int a, b, c, d, k;
int ans;
int fac[N];
int qpow(int a, int b, int p) {
	int res = 1;
	a %= p;
	while (b != 0) {
		if (b & 1) res = res * a % p;
		a = a * a % p;
		b >>= 1;
	}
	return res;
}
int C(int n, int m, int p) {
	if (m > n) return 0;
	return (fac[n] * qpow(fac[m], p - 2, p) % p * qpow(fac[n - m], p - 2, p) % p);
}
int lucas(int n, int m, int p = MOD) {
	if (m == 0) return 1;
	return C(n % p, m % p, p) * lucas(n / p, m / p, p) % p;
}
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> a >> b >> c >> d >> k;
	fac[0] = 1;
	for (int i = 1; i < N; ++i)
		fac[i] = fac[i - 1] * i % MOD;
	for (int i = 0; i <= k; ++i) {
		ans += (lucas(a, i) * lucas(b, i) % MOD * fac[i] % MOD * lucas(a + c - i, k - i) % MOD * lucas(d, k - i) * fac[k - i] % MOD);
		ans %= MOD;
	}
	cout << ans;
	return 0;
}

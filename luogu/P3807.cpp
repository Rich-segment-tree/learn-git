//【模板】卢卡斯定理/Lucas 定理
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef unsigned int uint;
typedef double db;
typedef long double ldb;
typedef string str;
#define int ll
//#define double ldb
#define mem(a,b) memset(a, b, sizeof(a))
#define debug(x) cerr << #x << '=' << x << ' '
const int N = 1e6 + 10;
int t, n, m, p;
int fac[N];//阶乘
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
int lucas(int n, int m, int p) {
	if (m == 0) return 1;
	return C(n % p, m % p, p) * lucas(n / p, m / p, p) % p;
}
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> t;
	while (t--) {
		cin >> n >> m >> p;
		fac[0] = 1;
		for (int i = 1; i <= p; ++i)
			fac[i] = fac[i - 1] * i % p;
		cout << lucas(n + m, n, p) << '\n';
	}
	return 0;
}

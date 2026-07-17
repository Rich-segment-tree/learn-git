//[HNOI2008] Ô½Óü
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef unsigned int uint;
typedef double db;
typedef long double ldb;
typedef string str;
#define mem(a,b) memset(a, b, sizeof(a))
#define debug(x) cerr << #x << '=' << x << ' '
#define int ll
//#define double ldb
const int MOD = 100003;
int n, m;
ll qpow(ll a, ll b, ll p) {
	ll res = 1;
	a %= p;
	while (b) {
		if (b & 1) res = (res * a) % p;
		a = (a * a) % p;
		b >>= 1;
	}
	return res;
}
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> m >> n;
	ll ans = qpow(m, n, MOD) - (m % MOD) * qpow(m - 1, n - 1, MOD) % MOD;
	ans = (ans + MOD) % MOD;
	cout << ans;
	return 0;
}

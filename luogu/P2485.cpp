// [SDOI2011] 计算器
#pragma GCC optimize("Ofast")
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define mem(a,b) memset(a, b, sizeof(a))
#define debug(x) cerr << #x << '=' << x << ' '
//#define int ll
ll t, opt, y, z, p;
ll qpow(ll a, ll b, ll p) {
	ll res = 1;
	while (b != 0) {
		if ((b & 1) == 1) res = res * a % p;
		a = a * a % p;
		b >>= 1;
	}
	return res;
}
ll gcd(ll a, ll b) {
	return b ? gcd(b, a % b) : a;
}
ll bsgs(ll a, ll b, ll p) {// a^x === b mod p
	map<ll, ll> hash;//建立hash表
	hash.clear();
	b %= p;
	ll t = (int)sqrt(p) + 1;
	for (int i = 0; i < t; ++i)
		hash[1ll * b * qpow(a, i, p) % p] = i;
	a = qpow(a, t, p);
	if (a == 0) return b == 0 ? 1 : -1;
	for (int i = 0; i <= t; ++i) {
		ll val = qpow(a, i, p);
		int j = hash.find(val) == hash.end() ? -1 : hash[val];
		if (j >= 0 && i * t - j >= 0) return i * t - j;
	}
	return -1;
}
int main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> t >> opt;
	while (t--) {
		cin >> y >> z >> p;
		if (opt == 1)
			cout << qpow(y, z, p) << '\n';
		if (opt == 2) {
			if (z % gcd(y, p) != 0)
				cout << "Orz, I cannot find x!\n";
			else cout << qpow(y, p - 2, p) * z % p << '\n';
		}
		if (opt == 3) {
			int ans = bsgs(y, z, p);
			if (ans == -1)
				cout << "Orz, I cannot find x!\n";
			else cout << ans << '\n';
		}
	}
	return 0;
}

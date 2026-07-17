//
//#define LOCAL
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using uint = unsigned int;
using db = double;
using ldb = long double;
using str = std::string;
using pii = std::pair<int, int>;
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(int i = (a); i >= (b); --i)
#define mp make_pair
#define popb pop_back
#define popf pop_front
#define pushb push_back
#define pushf push_front
#define ft first
#define sd second
#define Mem(a, b) memset(a, b, sizeof a)
#define Debug(x) cerr << #x << '=' << x << ' '
#define File(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
//#define int ll
//#define double ldb
const ll p = 1e9 + 7;
const ll inv25 = 280000002;
int t, n;
ll Qpow(ll a, ll b) {
	ll res = 1;
	while (b) {
		if (b & 1)
			res = res * a % p;
		a = a * a % p;
		b >>= 1;
	}
	return res;
}
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0), std::cout.tie(0);
	cin >> t;
	while (t--) {
		cin >> n;
		ll m = (n + 1) / 2;
		ll res1 = (2 * m - 1) * Qpow(26, m + 1) % p;
		ll res2 = 2 * (Qpow(26, m + 1) - 26 * 26 + p) % p * inv25 % p;
		cout << (res1 - res2 - 26 + p) % p * inv25 % p << '\n';
	}
	return 0;
}
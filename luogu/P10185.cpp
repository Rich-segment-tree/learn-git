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
const int N = 2e5 + 10;
const ll p = 1e9 + 7;
int n;
ll s, a[N], v[N];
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
ll ans;
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0), std::cout.tie(0);
	cin >> n;
	rep(i, 1, n) cin >> a[i], s += a[i];
	rep(i, 1, n) cin >> v[i];
	rep(i, 1, n) {
		ans += (Qpow(2, s - a[i]) * (Qpow(v[i] + 1, a[i]) - 1) % p);
		ans %= p;
	}
	cout << ans;
	return 0;
}
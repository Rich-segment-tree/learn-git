// [蓝桥杯 2024 国 B] 数星星
#include <bits/stdc++.h>
using std::cin;
using std::cout;
using ll = long long;
using ull = unsigned long long;
using uint = unsigned int;
using db = double;
using ldb = long double;
using str = std::string;
using pii = std::pair<int, int>;
using pll = std::pair<ll, ll>;
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(int i = (a); i >= (b); --i)
#define mp make_pair
#define ft first
#define sd second
#define ppb pop_back
#define ppf pop_front
#define pb push_back
#define pf push_front
#define eb emplace_back
#define ef emplace_front
#define clr clear
#define ins insert
#define ers erase
#define Mem(a, b) memset(a, b, sizeof a)
#define Copy(a, b) memcpy(a, b, sizeof b)
#define Debug(x) std::cerr << #x << '=' << x << ' '
#define File(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
// #define int ll
// #define double ldb
const int MAXN = 1e5 + 10;
const ll p = 1e9 + 7;
int n, l, r, du[MAXN];
ll fac[MAXN], invfac[MAXN], inv[MAXN];
ll Qpow(ll a, ll b) {
	ll res = 1;
	for (; b; a = a * a % p, b >>= 1)
		if (b & 1) res = res * a % p;
	return res;
}
void init() {
	fac[0] = 1;
	rep(i, 1, n) fac[i] = fac[i - 1] * i % p;
	inv[0] = inv[1] = 1;
	rep(i, 2, n) inv[i] = (p - p / i) * inv[p % i] % p;
	invfac[0] = 1;
	rep(i, 1, n) invfac[i] = invfac[i - 1] * inv[i] % p;
}
ll C(int n, int m) {
	if (n < 0 || m < 0 || n < m) return 0;
	return fac[n] * invfac[m] % p * invfac[n - m] % p;
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n;
	rep(i, 1, n - 1) {
		int u, v;
		cin >> u >> v;
		++du[u];
		++du[v];
	}
	cin >> l >> r;
	init();
	ll ans = 0;
	rep(i, 1, n) {
		rep(j, l - 1, std::min(r - 1, du[i])) {
			(ans += C(du[i], j)) %= p;
		}
	}
	cout << ans;
	return 0;
}

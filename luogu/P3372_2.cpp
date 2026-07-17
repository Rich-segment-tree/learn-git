//
#include <bits/stdc++.h>
using std::cin;
using std::cout;
using std::max;
using std::min;
using std::swap;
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
#define tplTp template<typename Tp>
#define tplTpArgs template<typename Tp, typename Args>
#define il inline
#define cil constexpr inline
tplTpArgs il void Max(Tp &x, Args y) { if (x < y) x = y; }
tplTpArgs il void Min(Tp &x, Args y) { if (x > y) x = y; }
const ll P = 1e9 + 7;
tplTpArgs il void ModAdd(Tp &x, Args y) { x += y; if (x >= P) x -= P; if (x < 0) x += P; }
tplTpArgs il void ModSub(Tp &x, Args y) { x -= y; if (x < 0) x += P; }
tplTpArgs il void ModMul(Tp &x, Args y) { (x *= y) %= P; if (x < 0) x += P; }
// #define int ll
// #define double ldb
const int MAXN = 1e5;
ll a[MAXN];
ll t1[MAXN], t2[MAXN];
int n, m;
int LowBit(int x) { return x & (-x); }
void Add(int p, ll v) {
	for (int i = p; i <= n; i += LowBit(i))
		t1[i] += v, t2[i] += v * p;
}
ll Sum(int p) {
	ll res = 0;
	for (int i = p; i; i -= LowBit(i))
		res += (p + 1) * t1[i] - t2[i];
	return res;
}
ll Query(int x, int y) {
	return Sum(y) - Sum(x - 1);
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m;
	rep(i, 1, n) {
		cin >> a[i];
		Add(i, a[i] - a[i - 1]);
	}
	while (m--) {
		int opt, x, y;
		ll k;
		cin >> opt >> x >> y;
		if (opt == 1) {
			cin >> k;
			Add(x, k), Add(y + 1, -k);
		}
		else
			cout << Query(x, y) << '\n';
	}
	return 0;
}
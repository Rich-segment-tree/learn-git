//【模板】拉格朗日插值
#include <bits/stdc++.h>
using std::cin;
using std::cout;
using std::cerr;
using std::max;
using std::min;
using std::swap;
using std::sort;
using std::unique;
using std::lower_bound;
using std::upper_bound;

#define tplTp template<typename Tp>
#define tplTpArgs template<typename Tp, typename Args>
#define tplKV template<typename Key, typename Value>
using ll = long long;
using ull = unsigned long long;
// using lll = __int128;
using db = double;
using ldb = long double;
using str = std::string;
using pii = std::pair<int, int>;
using pll = std::pair<ll, ll>;
tplTp using vec = std::vector<Tp>;
tplTp using que = std::queue<Tp>;
tplTp using maxheap = std::priority_queue<Tp>;
tplTp using minheap = std::priority_queue<Tp, vec<Tp>, std::greater<Tp> >;
using std::deque;
using std::stack;
using std::map;
tplKV using umap = std::unordered_map<Key, Value>;
using std::set;
tplTp using uset = std::unordered_set<Tp>;
using std::bitset;
constexpr int inf = 0x3f3f3f3f;
constexpr ll INF = 0x3f3f3f3f3f3f3f3fll;

#define rep(i, a, b) for (int i = (a); i <= (b); ++i)
#define pre(i, a, b) for (int i = (a); i >= (b); --i)
#define per(i, x) for (auto &i : x)
#define iter(i, x) for (auto i = x.begin(); i != x.end(); ++i)
#define ft first
#define sd second
#define Mem(a, b) memset(a, b, sizeof a)
#define il inline

tplTpArgs il void Max(Tp &x, Args y) { if (y > x) x = y; }
tplTpArgs il void Min(Tp &x, Args y) { if (y < x) x = y; }
constexpr int P = 998244353;
tplTpArgs il void ModAdd(Tp &x, Args y) { x += y; if (x >= P) x -= P; if (x < 0) x += P; }
tplTpArgs il void ModSub(Tp &x, Args y) { x -= y; if (x < 0) x += P; }
// #define int ll
// #define double ldb

const int MAXN = 2e3 + 5;
ll Qpow(ll a, ll b) {
	ll res = 1;
	for (; b; a = a * a % P, b >>= 1)
		if (b & 1) res = res * a % P;
	return res;
}
ll Inv(ll a) { return Qpow(a, P - 2); }
ll Lagrange(vec<ll> &x, vec<ll> &y, int k) {
	ll res = 0;
	int len = x.size();
	rep(i, 0, len - 1) {
		ll zi = 1, mu = 1;
		rep(j, 0, len - 1) {
			if (i == j) continue;
			zi = zi * ((k - x[j] + P) % P) % P;
			mu = mu * ((x[i] - x[j] + P) % P) % P;
		}
		res += y[i] * (zi * Inv(mu) % P) % P;
		res %= P;
	}
	return res;
}
int n, k;
void Solve() {
	cin >> n >> k;
	ModAdd(k, 0);
	vec<ll> a, b;
	rep(i, 1, n) {
		ll x, y;
		cin >> x >> y;
		ModAdd(x, 0);
		ModAdd(y, 0);
		a.push_back(x);
		b.push_back(y);
	}
	cout << Lagrange(a, b, k);
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	//	freopen(".in", "r", stdin);
	//	freopen(".out", "w", stdout);
	int t = 1;
	for (/*cin >> t*/; t--;)
		Solve();
	return 0;
}

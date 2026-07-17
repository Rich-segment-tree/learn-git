//[HAOI2010] 订货
#include <bits/stdc++.h>

#define tplTp template<typename Tp>
#define tplTpArgs template<typename Tp, typename Args>
#define tplKV template<typename Key, typename Value>

#define rep(i, a, b) for (int i = (a); i <= (b); ++i)
#define rep1(i, a, b) for (int i = (a); i < (b); ++i)
#define rep2(i, a, b, c) for (int i = (a); i <= (b); i += (c))
#define per(i, a, b) for (int i = (a); i >= (b); --i)
#define per1(i, a, b) for (int i = ((a) - 1); i >= b; --i)
#define per2(i, a, b, c) for (int i = (a); i >= b; i -= (c))
#define each(i, x) for (auto &i : x)
#define iter(i, x) for (auto i = x.begin(); i != x.end(); ++i)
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
#define si(c) (int)((c).size())
#define Sort(v) sort(v.begin(), v.end())
#define Rev(v) reverse(v.begin(), v.end())
#define Unique(v) SORT(v), v.erase(unique(v.begin(), v.end()), v.end())
#define Mem(a, b) memset(a, b, sizeof a)
#define il inline

bool st;
namespace Rich {
using std::cin;
using std::cout;
using std::cerr;
using std::endl;
using std::fixed;
using std::setprecision;
using std::flush;
using std::istream;
using std::ostream;
struct FastIO { FastIO() { cin.tie(nullptr)->sync_with_stdio(false); } } _;

using std::max;
using std::min;
tplTpArgs il void Max(Tp &x, Args y) { if (y > x) x = y; }
tplTpArgs il void Min(Tp &x, Args y) { if (y < x) x = y; }
using std::swap;
using std::fill;
using std::sort;
using std::reverse;
using std::unique;
using std::lower_bound;
using std::upper_bound;

using ll = long long;
using ull = unsigned long long;
using db = double;
using ld = long double;
using str = std::string;
#ifdef __SIZEOF_INT128__
using lll = __int128;
using ulll = unsigned __int128;
istream &operator >> (istream &is, lll &x) {
	str s; is >> s;
	x = 0;
	bool neg = false;
	for (char c : s)
		if (c == '-') neg = true;
		else x = x * 10 + (c - '0');
	if (neg) x = -x;
	return is;
}
ostream &operator << (ostream &os, lll x) {
	if (x < 0) os << '-', x = -x;
	static char buf[40];
	int pos = 0;
	do {
		buf[pos++] = '0' + (x % 10);
		x /= 10;
	} while (x > 0);
	while (pos > 0)
		os << buf[--pos];
	return os;
}
istream &operator >> (istream &is, ulll &x) {
	str s; is >> s;
	x = 0;
	for (char c : s) x = x * 10 + (c - '0');
	return is;
}
ostream &operator << (ostream &os, ulll x) {
	static char buf[40];
	int pos = 0;
	do {
		buf[pos++] = '0' + (x % 10);
		x /= 10;
	} while (x > 0);
	while (pos > 0)
		os << buf[--pos];
	return os;
}
#endif // __SIZEOF_INT128__
using std::pair;
using pii = pair<int, int>;
using pil = pair<int, ll>;
using pli = pair<ll, int>;
using pll = pair<ll, ll>;
tplTp using vec = std::vector<Tp>;
tplTp using que = std::queue<Tp>;
using std::deque;
using std::stack;
using std::priority_queue;
tplTp using minheap = priority_queue<Tp, vec<Tp>, std::greater<Tp> >;
tplTp using maxheap = priority_queue<Tp, vec<Tp>, std::less<Tp> >;

using std::map;
tplKV using umap = std::unordered_map<Key, Value>;
using std::set;
tplTp using uset = std::unordered_set<Tp>;
using std::bitset;
using Graph = vec<vec<int> >;
using Tree = Graph;

static constexpr int inf = 0x3f3f3f3f;
static constexpr ll INF = 0x3f3f3f3f3f3f3f3fll;
constexpr static int mod197 = 1e9 + 7;
constexpr static int mod998 = 998244353;
constexpr static int P = mod197;
il static constexpr ll Qpow(ll a, ll b, ll p = P) {
	ll res = 1;
	for (a %= p; b; a = a * a % p, b >>= 1)
		if (b & 1) res = res * a % p;
	return res;
}
il static constexpr ll Inv(ll a, ll p = P) { return Qpow(a, p - 2, p); }

template<const int p>
class Modint {
  private:
	int val;
	static constexpr Modint NewModint(int x) {
		Modint res; res.val = x; return res;
	}
	static constexpr int Mod(ll x) {
		x %= p; return x < 0 ? x + p : x;
	}
  public:
	constexpr Modint() : val(0) {}
	constexpr Modint(int x) : val(Mod(x)) {}
	constexpr Modint(ll x) : val(Mod(x)) {}
	constexpr Modint(const Modint &x) = default;

	constexpr operator int() const { return val; }
	constexpr operator ll() const { return val; }

	constexpr Modint operator - () const { return NewModint(val == 0 ? val : p - val); }

	Modint &operator = (const Modint &x) = default;
	Modint &operator = (ll x) { val = Mod(x); return *this; }
	Modint &operator = (int x) { val = Mod(x); return *this; }

	constexpr Modint operator + (const Modint &x) const {
		int res = val + x.val;
		return NewModint(res >= p ? res - p : res);
	}
	constexpr Modint operator - (const Modint &x) const {
		int res = val - x.val;
		return NewModint(res < 0 ? res + p : res);
	}
	constexpr Modint operator * (const Modint &x) const {
		return NewModint((ll)val * x.val % p);
	}
	constexpr Modint operator / (const Modint &x) const {
		return NewModint((ll)val * Inv(x.val, p) % p);
	}

	Modint &operator += (const Modint &x) { if ((val += x.val) >= p) val -= p; return *this; }
	Modint &operator -= (const Modint &x) { if ((val -= x.val) < 0) val += p; return *this; }
	Modint &operator *= (const Modint &x) { val = (ll)val * x.val % p; return *this; }
	Modint &operator /= (const Modint &x) { val = (ll)val * Inv(x.val, p) % p; return *this; }

	Modint &operator ++ () { if (++val == p) val = 0; return *this; }
	Modint &operator -- () { if (--val < 0) val = p - 1; return *this; }
	Modint operator ++ (int) { Modint tmp = *this; ++*this; return tmp; }
	Modint operator -- (int) { Modint tmp = *this; --*this; return tmp; }

	friend constexpr Modint operator + (int x, const Modint &y) { return Modint(x) + y; }
	friend constexpr Modint operator - (int x, const Modint &y) { return Modint(x) - y; }
	friend constexpr Modint operator * (int x, const Modint &y) { return Modint(x) * y; }
	friend constexpr Modint operator / (int x, const Modint &y) { return Modint(x) / y; }
	friend constexpr Modint operator + (ll x, const Modint &y) { return Modint(x) + y; }
	friend constexpr Modint operator - (ll x, const Modint &y) { return Modint(x) - y; }
	friend constexpr Modint operator * (ll x, const Modint &y) { return Modint(x) * y; }
	friend constexpr Modint operator / (ll x, const Modint &y) { return Modint(x) / y; }

	friend constexpr Modint operator + (const Modint &x, int y) { return x + Modint(y); }
	friend constexpr Modint operator - (const Modint &x, int y) { return x - Modint(y); }
	friend constexpr Modint operator * (const Modint &x, int y) { return x * Modint(y); }
	friend constexpr Modint operator / (const Modint &x, int y) { return x / Modint(y); }
	friend constexpr Modint operator + (const Modint &x, ll y) { return x + Modint(y); }
	friend constexpr Modint operator - (const Modint &x, ll y) { return x - Modint(y); }
	friend constexpr Modint operator * (const Modint &x, ll y) { return x * Modint(y); }
	friend constexpr Modint operator / (const Modint &x, ll y) { return x / Modint(y); }

	friend constexpr bool operator == (const Modint &a, const Modint &b) { return a.val == b.val; }
	friend constexpr bool operator != (const Modint &a, const Modint &b) { return a.val != b.val; }
	friend constexpr bool operator < (const Modint &a, const Modint &b) { return a.val < b.val; }
	friend constexpr bool operator <= (const Modint &a, const Modint &b) { return a.val <= b.val; }
	friend constexpr bool operator > (const Modint &a, const Modint &b) { return a.val > b.val; }
	friend constexpr bool operator >= (const Modint &a, const Modint &b) { return a.val >= b.val; }

	friend istream &operator >> (istream &is, Modint &x) {
		ll tmp; is >> tmp; x.val = x.Mod(tmp); return is;
	}
	friend ostream &operator << (ostream &os, const Modint &x) {
		return os << x.val;
	}
};
using mint = Modint<P>;

tplTp il Tp LowBit(Tp x) { return x & (-x); }
tplTp il Tp ClearLowBit(Tp x) { return x & (x - 1); }
il ll Bin(int x) { return 1ll << x; }
tplTp il Tp SetBit(Tp x, int i) { return x | Bin(i); }
tplTp il Tp ClrBit(Tp x, int i) { return x & (~Bin(i)); }
tplTp il Tp FlipBit(Tp x, int i) { return x ^ Bin(i); }
tplTp il int GetBit(Tp x, int i) { return (x >> i) & 1; }
tplTp il Tp Average(Tp x, Tp y) { return (x & y) + ((x ^ y) >> 1); }
tplTp il int LastBits(Tp x, int i) { return x & (Bin(i) - 1); }
tplTp il bool CheckAdjacent1(Tp x, int i) { return x & (x >> 1); }
tplTp il int CountBit(Tp x) {
	int res = 0;
	for (; x; ++res) x &= (x - 1);
	return res;
}
} using namespace Rich;

#ifdef Rich1
#include "Debug.h"
#else
#define DBG(...)
#define DBGARR(x, l, r)
#endif
// #define int ll
// #define double ld

const int MAXN = 55, MAXM = MAXN * 3 * 2;
int n, m, S;
int s = 53, t = 54;
struct Edge {
	int v, cap, flow, cost, nx;
} e[MAXM];
int h[MAXN], idx;
void AddEdge(int u, int v, int w, int cost) {
	e[idx] = {v, w, 0, cost, h[u]}; h[u] = idx++;
	e[idx] = {u, 0, w, -cost, h[v]}; h[v] = idx++;
}
int dis[MAXN], viscnt[MAXN];
bool inque[MAXN];
int lst[MAXN];
bool Spfa() {
	Mem(dis, 0x3f), Mem(viscnt, 0);
	Mem(inque, 0);
	que<int> q;
	dis[s] = 0;
	q.push(s), inque[s] = 1;
	while (!q.empty()) {
		int u = q.front(); q.pop();
		inque[u] = 0;
		++viscnt[u];
		if (viscnt[u] > n) return false;
		for (int i = h[u]; ~i; i = e[i].nx) {
			int v = e[i].v, cap = e[i].cap, cost = e[i].cost;
			if (dis[v] > dis[u] + cost && cap) {
				dis[v] = dis[u] + cost;
				if (!inque[v]) q.push(v), inque[v] = 1;
			}
		}
	}
	return dis[t] != inf;
}
bool vis[MAXN];
int ans;
int Dfs(int u, int flow) {
	if (u == t || !flow) return flow;
	vis[u] = 1;
	int res = 0;
	for (int &i = lst[u]; ~i; i = e[i].nx) {
		int v = e[i].v, cap = e[i].cap, cost = e[i].cost;
		if (!vis[v] && dis[v] == dis[u] + cost && cap) {
			int x = Dfs(v, min(flow, cap));
			if (x) {
				e[i].cap -= x, e[i].flow += x;
				e[i ^ 1].cap += x; e[i ^ 1].flow -= x;
				res += x;
				flow -= x;
				ans += x * cost;
			}
			if (!flow) return res;
		}
	}
	return res;
}
void Solve() {
	cin >> n >> m >> S;
	rep1(i, 1, n) {
		AddEdge(i, i + 1, S, m);
	}
	rep(i, 1, n) {
		int u; cin >> u;
		AddEdge(i, t, u, 0);
	}
	rep(i, 1, n) {
		int d; cin >> d;
		AddEdge(s, i, inf, d);
	}
	while (Spfa()) {
		rep(i, 0, t) lst[i] = h[i];
		Mem(vis, 0);
		Dfs(s, inf);
	}
	cout << ans;
}
bool ed;

int main() {
	// freopen(".in", "r", stdin);
	// freopen(".out", "w", stdout);
	// cerr << (&st - &ed) / 1024.0 / 1024.0 << "MB\n";
	Mem(h, -1);
	int t = 1;
	for (/*cin >> t*/; t--;)
		Solve();
	return 0;
}

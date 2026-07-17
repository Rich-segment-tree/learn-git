//[ICPC-Beijing 2006] 狼抓兔子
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
tplTp using maxheap = std::priority_queue<Tp>;
tplTp using minheap = std::priority_queue<Tp, vec<Tp>, std::greater<Tp> >;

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
il ll Qpow(ll a, ll b, ll p = P) {
	ll res = 1;
	for (a %= p; b; a = a * a % p, b >>= 1)
		if (b & 1) res = res * a % p;
	return res;
}
il ll Inv(ll a, ll p = P) { return Qpow(a, p - 2, p); }

template<const int p>
class Modint {
  private:
	int val;
	constexpr ll Mod(ll x) const {
		if (0 <= x && x < p) return x;
		if (-p <= x && x < 0) return x + p;
		x %= p; return (x < 0 ? x + p : x);
	}
	Modint(int x, bool notmod) : val(x) {}
  public:
	constexpr Modint() : val(0) {}
	constexpr Modint(int x) : val(Mod(x)) {}
	constexpr Modint(ll x) : val(Mod(x)) {}
	constexpr Modint(const Modint &x) = default;
	operator int() const { return val; }
	operator ll() const { return val; }
	Modint operator - () const { return Modint(-val); }
	Modint &operator = (const Modint &x) = default;
	Modint &operator = (ll x) { val = Mod(x); return *this; }
	Modint &operator = (int x) { val = Mod(x); return *this; }
	Modint operator + (const Modint &x) const {
		int res = val + x.val;
		return (res >= p ? Modint(res - p, true) : Modint(res, true));
	}
	Modint operator - (const Modint &x) const {
		int res = val - x.val;
		return (res < 0 ? Modint(res + p, true) : Modint(res, true));
	}
	Modint operator * (const Modint &x) const {
		return Modint((ll)val * x.val % p, true);
	}
	Modint operator / (const Modint &x) const {
		return Modint((ll)val * Inv(x.val, p) % p, true);
	}
	Modint &operator += (const Modint &x) { val += x.val; if (val >= p) val -= p; return *this; }
	Modint &operator -= (const Modint &x) { val -= x.val; if (val < 0) val += p; return *this; }
	Modint &operator *= (const Modint &x) { val = (ll)val * x.val % p; return *this; }
	Modint &operator /= (const Modint &x) { val = (ll)val * Inv(x.val, p) % p; return *this; }
	Modint &operator ++ () { ++val; if (val >= p) val -= p; return *this; }
	Modint operator ++ (int) { Modint tmp = *this; ++*this; return tmp; }
	Modint &operator -- () { --val; if (val < 0) val += p; return *this; }
	Modint operator -- (int) { Modint tmp = *this; --*this; return tmp; }
	friend Modint operator + (int x, const Modint &y) { return Modint(x) + y; }
	friend Modint operator - (int x, const Modint &y) { return Modint(x) - y; }
	friend Modint operator * (int x, const Modint &y) { return Modint(x) * y; }
	friend Modint operator / (int x, const Modint &y) { return Modint(x) / y; }
	friend Modint operator + (ll x, const Modint &y) { return Modint(x) + y; }
	friend Modint operator - (ll x, const Modint &y) { return Modint(x) - y; }
	friend Modint operator * (ll x, const Modint &y) { return Modint(x) * y; }
	friend Modint operator / (ll x, const Modint &y) { return Modint(x) / y; }
	bool operator == (const Modint &x) const { return val == x.val; }
	bool operator != (const Modint &x) const { return val != x.val; }
	bool operator < (const Modint &x) const { return val < x.val; }
	bool operator <= (const Modint &x) const { return val <= x.val; }
	bool operator > (const Modint &x) const { return val > x.val; }
	bool operator >= (const Modint &x) const { return val >= x.val; }
	friend std::istream &operator >> (std::istream &is, Modint &x) {
		ll tmp; is >> tmp; x.val = x.Mod(tmp); return is;
	}
	friend std::ostream &operator << (std::ostream &os, const Modint &x) {
		os << x.val; return os;
	}
};
using mint = Modint<P>;

tplTp il Tp LowBit(Tp x) { return x & (-x); } // 取最低位 1
tplTp il Tp ClearLowBit(Tp x) { return x & (x - 1); } // 清除最低位 1
il ll Bin(int x) { return 1ll << x; } // 2 ^ i
tplTp il Tp SetBit(Tp x, int i) { return x | (Bin(i)); } // 将第 i 位赋值为 1
tplTp il Tp ClearBit(Tp x, int i) { return x & (~Bin(i)); } // 将第 i 位赋值为 0
tplTp il Tp FlipBit(Tp x, int i) { return x ^ Bin(i); } // 反转第 i 位
tplTp il int GetBit(Tp x, int i) { return (x >> i) & 1; } // 获取第 i 位
tplTp il Tp Average(Tp x, Tp y) { return (x & y) + ((x ^ y) >> 1); } // 两个正整数的平均数
tplTp il int LastBits(Tp x, int i) { return x & (Bin(i) - 1); } // 获取 x 二进制后 i 位
tplTp il bool CheckAdjacent1(Tp x, int i) { return x & (x >> 1); } // 检查相邻的 1
tplTp il int CountBit(Tp x) { // 数二进制 1 的个数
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
// #define double ldb

const int MAXN = 1e6 + 5, MAXM = MAXN * 3 * 2;
int n, m;
int s, t;
struct Edge {
	int v;
	ll cap;
	int nx;
} e[MAXM];
int h[MAXN], idx;
void AddEdge(int u, int v, ll w = 1) {
	e[idx] = {v, w, h[u]}; h[u] = idx++;
}
int Shift(int x, int y) { return (x - 1) * m + y; }
int dep[MAXN];
bool Bfs() {
	Mem(dep, 0);
	que<int> q; q.push(s); dep[s] = 1;
	while (!q.empty()) {
		int u = q.front(); q.pop();
		for (int i = h[u]; ~i; i = e[i].nx) {
			int v = e[i].v;
			ll cap = e[i].cap;
			if (!dep[v] && cap) {
				dep[v] = dep[u] + 1;
				q.push(v);
				if (v == t) return true;
			}
		}
	}
	return false;
}
int lst[MAXN];
ll Dfs(int u, ll flow) {
	if (u == t || flow == 0) return flow;
	ll res = 0;
	for (int &i = lst[u]; ~i; i = e[i].nx) {
		int v = e[i].v;
		ll cap = e[i].cap;
		if (dep[v] == dep[u] + 1 && cap) {
			ll x = Dfs(v, min(cap, flow));
			if (x) {
				e[i].cap -= x;
				e[i ^ 1].cap += x;
				res += x;
				flow -= x;
			}
		}
		if (flow == 0) break;
	}
	return res;
}
void Solve() {
	Mem(h, -1);
	cin >> n >> m;
	rep(i, 1, n) {
		rep(j, 1, m - 1) {
			ll x; cin >> x;
			AddEdge(Shift(i, j), Shift(i, j + 1), x);
			AddEdge(Shift(i, j + 1), Shift(i, j), x);
		}
	}
	rep(i, 1, n - 1) {
		rep(j, 1, m) {
			ll x; cin >> x;
			AddEdge(Shift(i, j), Shift(i + 1, j), x);
			AddEdge(Shift(i + 1, j), Shift(i, j), x);
		}
	}
	rep(i, 1, n - 1) {
		rep(j, 1, m - 1) {
			ll x; cin >> x;
			AddEdge(Shift(i, j), Shift(i + 1, j + 1), x);
			AddEdge(Shift(i + 1, j + 1), Shift(i, j), x);
		}
	}
	s = Shift(1, 1), t = Shift(n, m);
	ll ans = 0;
	while (Bfs()) {
		rep(i, 0, t) lst[i] = h[i];
		ans += Dfs(s, INF);
	}
	cout << ans;
}
void Clear() {
}
bool ed;

int main() {
	// freopen(".in", "r", stdin);
	// freopen(".out", "w", stdout);
	// cerr << (&st - &ed) / 1024.0 / 1024.0 << "MB\n";
	int t = 1;
	for (/*cin >> t*/; t--;) {
		Solve();
		Clear();
	}
	return 0;
}

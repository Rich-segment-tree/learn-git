//[ZJOI2009] 假期的宿舍
#include <bits/stdc++.h>

#define tplTp template<typename Tp>
#define tplTpArgs template<typename Tp, typename Args>
#define tplKV template<typename Key, typename Value>

#define rep(i, a, b) for (int i = (a); i <= (b); ++i)
#define rep1(i, a, b) for (int i = (a); i < (b); ++i)
#define rep2(i, a, b) for (int i = (a); i <= (b); i += (c))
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
using std::fixed;
using std::setprecision;
using std::flush;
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
#ifdef __SIZEOF_INT128__
using lll = __int128;
using ulll = unsigned __int128;
#endif // SIZEOF_INT128
using db = double;
using ld = long double;
using str = std::string;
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
il ll Qpow(ll a, ll b) {
	ll res = 1;
	a %= P;
	for (; b; a = a * a % P, b >>= 1)
		if (b & 1) res = res * a % P;
	return res;
}
il ll Inv(ll a) { return Qpow(a, P - 2); }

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
		return Modint((ll)val * Inv(x.val) % p, true);
	}
	Modint &operator += (const Modint &x) { val += x.val; if (val >= p) val -= p; return *this; }
	Modint &operator -= (const Modint &x) { val -= x.val; if (val < 0) val += p; return *this; }
	Modint &operator *= (const Modint &x) { val = (ll)val * x.val % p; return *this; }
	Modint &operator /= (const Modint &x) { val = (ll)val * Inv(x.val) % p; return *this; }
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

const int MAXN = 65, MAXM = MAXN * MAXN + 2 * MAXN;
int n;
int s, t;
bool zaixiao[MAXN];
bool huijia[MAXN];
struct Edge {
	int v, cap, flow, nx;
} e[MAXM << 1];
int h[MAXN << 1], idx;
void AddEdge(int u, int v, int w = 1) {
	e[idx] = {v, w, 0, h[u]};
	h[u] = idx++;
	e[idx] = {u, 0, w, h[v]};
	h[v] = idx++;
}
int dep[MAXN << 1];
bool Bfs() {
	Mem(dep, 0);
	que<int> q; q.push(s); dep[s] = 1;
	while (!q.empty()) {
		int u = q.front(); q.pop();
		DBG(u);
		for (int i = h[u]; ~i; i = e[i].nx) {
			int v = e[i].v, cap = e[i].cap;
			if (!dep[v] && cap) {
				dep[v] = dep[u] + 1;
				q.push(v);
				if (v == t) return true;
			}
		}
	}
	return false;
}
int lst[MAXN << 1];
int Dfs(int u, int flow) {
	if (u == t || !flow) return flow;
	int res = 0;
	for (int &i = lst[u]; ~i; i = e[i].nx) {
		int v = e[i].v, cap = e[i].cap;
		if (dep[v] == dep[u] + 1 && cap) {
			int x = Dfs(v, min(flow, cap));
			if (x) {
				e[i].flow += x; e[i].cap -= x;
				e[i ^ 1].flow -= x; e[i ^ 1].cap += x;
				res += x;
				flow -= x;
			}
			if (flow == 0) return res;
		}
	}
	return res;
}
void Solve() {
	cin >> n;
	s = 2 * n + 1; t = 2 * n + 1 + 1;
	rep(i, 1, n) {
		cin >> zaixiao[i];
		if (zaixiao[i])
			AddEdge(n + i, t);
	}
	int tot = 0; // 住校人数
	rep(i, 1, n) {
		cin >> huijia[i];
		if ((!zaixiao[i]) || (zaixiao[i] && !huijia[i]))
			AddEdge(s, i), ++tot;
	}
	rep(i, 1, n) rep(j, 1, n) {
		int x; cin >> x;
		if (x == 1 || i == j) AddEdge(i, n + j);
	}
	int ans = 0;
	while (Bfs()) {
		rep(i, 0, t) lst[i] = h[i];
		ans += Dfs(s, inf);
	}
	if (ans == tot) cout << "^_^\n";
	else cout << "T_T\n";
}
void Clear() {
	Mem(h, -1), idx = 0;
	Mem(zaixiao, 0);
	Mem(huijia, 0);
}
bool ed;

int main() {
	// freopen(".in", "r", stdin);
	// freopen(".out", "w", stdout);
	// cerr << (&st - &ed) / 1024.0 / 1024.0 << "MB\n";
	int t = 1;
	Clear();
	for (cin >> t; t--;) {
		Solve();
		Clear();
	}
	return 0;
}

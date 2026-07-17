//Willem, Chtholly and Seniorious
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
#define all(c) (c).begin(), (c).end()
#define Sort(v) sort(all(v))
#define Rev(v) reverse(all(v))
#define Unique(v) Sort(v), v.erase(unique(all(v)), (v).end())
#define Mem(a, b) memset(a, b, sizeof a)
#define il inline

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
using uint = unsigned int;
using db = double;
using ld = long double;
using str = std::string;
#ifdef __SIZEOF_INT128__
using lll = __int128;
using ulll = unsigned __int128;
istream &operator >> (istream &is, lll &x) {
	str s; is >> s; x = 0; bool neg = false;
		for (char c : s) if (c == '-') neg = true; else x = x * 10 + (c - '0');
	if (neg) x = -x;
	return is;
}
ostream &operator << (ostream &os, lll x) {
	if (x < 0) os << '-', x = -x;
	static char buf[40]; int pos = 0;
	do { buf[pos++] = (x % 10) + '0'; x /= 10; } while (x > 0);
	while (pos > 0) os << buf[--pos];
	return os;
}
istream &operator >> (istream &is, ulll &x) {
	str s; is >> s; x = 0;
	for (char c : s) x = x * 10 + (c - '0');
	return is;
}
ostream &operator << (ostream &os, ulll x) {
	static char buf[40]; int pos = 0;
	do { buf[pos++] = '0' + (x % 10); x /= 10; } while (x > 0);
	while (pos > 0) os << buf[--pos];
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
tplTp using maxheap = priority_queue<Tp>;
tplTp using minheap = priority_queue<Tp, vec<Tp>, std::greater<Tp> >;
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
constexpr static bool PrimeP = true;
il constexpr static ll Qpow(ll a, ll b, ll p = P) {
	ll res = 1;
	for (a %= p; b; a = (ull)a * a % p, b >>= 1)
		if (b & 1) res = (ull)res * a % p;
	return res;
}
il ll Exgcd(ll a, ll b, ll &x, ll &y) {
	ll n = 0, m = 1, t, tmp;
	x = 1, y = 0;
	while (b) {
		tmp = a / b;
		t = n, n = x - tmp * n, x = t;
		t = m, m = y - tmp * m, y = t;
		t = b, b = a - tmp * b, a = t;
	}
	return a;
}
il ll Inv(ll a, bool Primep = PrimeP, ll p = P) {
	if (Primep) return Qpow(a, p - 2, p);
	ll x, y; ll g = Exgcd(a, p, x, y);
	assert(g == 1 && "逆元不存在: gcd(a, p) != 1");
	return (x % p + p) % p;
}
tplTp il Tp Gcd(Tp a, Tp b) {
	for (; b; a %= b, swap(a, b)) {}
	return a < 0 ? -a : a;
}
tplTp il Tp Lcm(Tp a, Tp b) {
	assert(a > 0 && b > 0 && "Lcm 仅支持正整数");
	return a / Gcd(a, b) * b;
}

template<const uint p, const bool Primep>
class Modint {
  private:
	uint val;
	static umap<uint, uint> invcache;
	static constexpr uint maxcachesize = 10 * 1024 * 1024 / sizeof(uint);
	static vec<uint> inv; static uint range;
	static constexpr Modint New(uint x) { Modint res; res.val = x; return res; }
	static constexpr uint Mod(ll x) {
		if (x < p && 0 <= x) return x;
		if (x < 0 && -p <= x) return x + p;
		x %= p; return x < 0 ? x + p : x;
	}
	static constexpr uint Qinv(uint a) {
		a = Mod(a);
		assert(a != 0 && "0 没有逆元");
		if (a <= range) return inv[a];
		if (invcache.size() > maxcachesize) return Inv(a, Primep, p);
		return invcache[a] ? invcache[a] : (invcache[a] = Inv(a, Primep, p));
	}
  public:
	constexpr Modint() : val(0) {}
	constexpr Modint(int x) : val(Mod(x)) {}
	constexpr Modint(ll x) : val(Mod(x)) {}
	constexpr Modint(const Modint &x) = default;
	static constexpr void Reserve(uint n) {
		static_assert(Primep, "Reserve 仅支持素数模");
		if (n <= range) return;
		inv.resize(n + 1); inv[1] = 1;
		uint st = range + 1; if (st < 2) st = 2;
		for (uint i = st; i <= n; ++i) inv[i] = (ull)(p - p / i) * inv[p % i] % p;
		range = n;
	}
	Modint &operator = (int x) { val = Mod(x); return *this; }
	Modint &operator = (ll x) { val = Mod(x); return *this; }
	Modint &operator = (const Modint &x) = default;
	constexpr bool operator !() { return !val; }
	constexpr Modint operator - () const { return New(val == 0 ? 0 : p - val); }
	constexpr Modint operator + (const Modint &x) const {
		uint res = val + x.val;
		return New(res >= p ? res - p : res);
	}
	constexpr Modint operator - (const Modint &x) const {
		int res = (int)val - (int)x.val;
		return New(res < 0 ? res + p : res);
	}
	constexpr Modint operator * (const Modint &x) const {
		if (val == 0 || x.val == 0) return New(0);
		ull res = (ull)val * x.val;
		return New(res >= p ? res % p : res);
	}
	constexpr Modint operator / (const Modint &x) const {
		assert((x.val != 0) && "Modint 除 0");
		if (val == 0 || x.val == 1) return *this;
		ull res = (ull)val * Qinv(x.val);
		return New(res >= p ? res % p : res);
	}
	Modint &operator += (const Modint &x) { return *this = *this + x; }
	Modint &operator -= (const Modint &x) { return *this = *this - x; }
	Modint &operator *= (const Modint &x) { return *this = *this * x; }
	Modint &operator /= (const Modint &x) { return *this = *this / x; }
	Modint &operator ++ () { if (++val == p) val = 0; return *this; }
	Modint &operator -- () { if (val == 0) val = p - 1; else --val; return *this; }
	Modint operator ++ (int) { Modint old = *this; ++*this; return old; }
	Modint operator -- (int) { Modint old = *this; --*this; return old; }
	friend istream &operator >> (istream &is, Modint &x) { ll num; is >> num; x.val = x.Mod(num); return is; }
	friend ostream &operator << (ostream &os, const Modint &x) { return os << x.val; }
};
template<const uint p, const bool Primep> typename Rich::umap<uint, uint> Rich::Modint<p, Primep>::invcache(1024);
template<const uint p, const bool Primep> typename Rich::vec<uint> Rich::Modint<p, Primep>::inv;
template<const uint p, const bool Primep> uint Rich::Modint<p, Primep>::range = 0;
using mint197 = Modint<mod197, true>;
using mint998 = Modint<mod998, true>;
using mint = Modint<P, PrimeP>;

tplTp il Tp LowBit(Tp x) { return x & (-x); }
tplTp il Tp ClearLowBit(Tp x) { return x & (x - 1); }
il ll Bin(int x) { return 1ll << x; }
tplTp il Tp SetBit(Tp x, int i) { return x | Bin(i); }
tplTp il Tp ClrBit(Tp x, int i) { return x & (~Bin(i)); }
tplTp il Tp FlipBit(Tp x, int i) { return x ^ Bin(i); }
tplTp il int GetBit(Tp x, int i) { return (x >> i) & 1; }
tplTp il Tp Average(Tp x, Tp y) { return (x & y) + ((x ^ y) >> 1); }
tplTp il int LastBits(Tp x, int i) { return x & (Bin(i) - 1); }
tplTp il bool CheckAdjacent1(Tp x) { return x & (x >> 1); }
tplTp il int CountBit(Tp x) { return __builtin_popcountll(x); }
} using namespace Rich;

#ifdef Rich1
#include "Debug.h"
#else
#define DBG(...)
#define DBGARR(x, l, r)
#endif
//#define int ll
//#define double ld

const int MAXN = 1e5 + 5, MAXM = 1e5 + 5;
int n, m;
int a[MAXN];
ll seed, vmax;
ll rnd() {
	ll ret = seed;
	seed = (seed * 7 + 13) % 1000000007;
	return ret;
}
struct ChthollyTree {
	struct Node {
		int l, r;
		mutable ll v;
		Node(int l, int r = 0, ll v = 0): l(l), r(r), v(v) {}
		bool operator < (const Node &oth) const {
			return l < oth.l;
		}
	};
	set<Node> s;
	auto Split(int pos) { // 将 pos 所在区间 [l, r] 分为 [l, pos - 1] [pos, r]
		auto it = s.lower_bound(Node(pos)); // 找到左端点大于等于 pos 的
		if (it != s.end() && it->l == pos) return it;
		--it; // 找到 pos 所在区间 [l, r]
		int l = it->l, r = it->r; ll v = it->v;
		s.erase(it);
		s.insert(Node(l, pos - 1, v));
		return s.insert(Node(pos, r, v)).ft;
	}
	void Assign(int l, int r, ll v) { // 区间推平
		auto itr = Split(r + 1), itl = Split(l);
		s.erase(itl, itr);
		s.insert(Node(l, r, v));
	}
	void Add(int l, int r, ll x) {
		auto itr = Split(r + 1), itl = Split(l);
		for (auto it = itl; it != itr; ++it)
			it->v += x;
	}
	struct Rank {
		ll num;
		int cnt;
		bool operator < (const Rank &oth) const {
			return num < oth.num;
		}
		Rank(ll num, int cnt) : num(num), cnt(cnt) {}
	};
	ll Kth(int l, int r, int k) {
		vec<Rank> v;
		auto itr = Split(r + 1), itl = Split(l);
		for (auto it = itl; it != itr; ++it)
			v.push_back(Rank(it->v, it->r - it->l + 1));
		Sort(v);
		rep1(i, 0, (int)v.size()) {
			if (v[i].cnt < k) k -= v[i].cnt;
			else return v[i].num;
		}
	}
	ll Powx(int l, int r, ll x, ll y) {
		ll res = 0;
		auto itr = Split(r + 1), itl = Split(l);
		for (auto it = itl; it != itr; ++it) {
			res = res + Qpow(it->v, x, y) * (it->r - it->l + 1) % y;
			if (res >= y) res -= y;
		}
		return res;
	}
} T;

void Solve() {
	cin >> n >> m >> seed >> vmax;
	T.s.insert(ChthollyTree::Node(1, n + 1, 0));
	rep(i, 1, n) a[i] = (rnd() % vmax) + 1;
	rep(i, 1, n) {
		T.Assign(i, i, a[i]);
	}
	rep(case_, 1, m) {
		int op, l, r, x, y;
		op = (rnd() % 4) + 1;
		l = (rnd() % n) + 1;
		r = (rnd() % n) + 1;
		if (l > r) swap(l, r);
		if (op == 3) x = (rnd() % (r - l + 1)) + 1;
		else x = (rnd() % vmax) + 1;
		if (op == 4) y = (rnd() % vmax) + 1;
		if (op == 1)
			T.Add(l, r, x);
		if (op == 2)
			T.Assign(l, r, x);
		if (op == 3)
			cout << T.Kth(l, r, x) << '\n';
		if (op == 4)
			cout << T.Powx(l, r, x, y) << '\n';
	}
}
int main() {
	//	freopen(".in", "r", stdin);
	//	freopen(".out", "w", stdout);
	int t = 1;
	for (/*cin >> t*/; t--;)
		Solve();
	return 0;
}

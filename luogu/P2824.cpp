//[HEOI2016/TJOI2016] 排序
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

const int MAXN = 1e5 + 5, MAXM = MAXN;
int n, m, q;
int a[MAXN];
struct Oper {
	int opt, l, r;
} op[MAXM];
struct Seg {
#define ls (p << 1)
#define rs (p << 1 | 1)
#define mid ((l + r) >> 1)
#define lson ls, l, mid
#define rson rs, mid + 1, r
	struct Node {
		int cnt1, cov;
		Node() { cnt1 = 0, cov = -1; }
		Node operator + (const Node &oth) const {
			Node res;
			res.cnt1 = this->cnt1 + oth.cnt1;
			return res;
		}
	} t[MAXN << 2];
	void Cov(int p, int l, int r, int v) {
		if (v == 0) t[p].cnt1 = 0;
		else t[p].cnt1 = r - l + 1;
		t[p].cov = v;
	}
	void PushDown(int p, int l, int r) {
		if (t[p].cov != -1) {
			Cov(lson, t[p].cov);
			Cov(rson, t[p].cov);
			t[p].cov = -1;
		}
	}
	void BuildTree(int p, int l, int r, int x) {
		if (l == r) {
			t[p].cnt1 = (a[l] >= x);
			return;
		}
		BuildTree(lson, x), BuildTree(rson, x);
		t[p] = t[ls] + t[rs];
	}
	void Modify(int p, int l, int r, int x, int y, int v) {
		if (x <= l && r <= y) {
			Cov(p, l, r, v);
			return;
		}
		PushDown(p, l, r);
		if (x <= mid) Modify(lson, x, y, v);
		if (y > mid) Modify(rson, x, y, v);
		t[p] = t[ls] + t[rs];
	}
	int Query1(int p, int l, int r, int x, int y) {
		if (x <= l && r <= y) return t[p].cnt1;
		PushDown(p, l, r);
		int res = 0;
		if (x <= mid) res += Query1(lson, x, y);
		if (y > mid) res += Query1(rson, x, y);
		return res;
	}
#undef mid
} T;
bool Check(int x) {
	T.BuildTree(1, 1, n, x);
	rep(i, 1, m) {
		int opt = op[i].opt, l = op[i].l, r = op[i].r;
		int cnt1 = T.Query1(1, 1, n, l, r);
		if (opt == 0) {
			if (l <= r - cnt1) T.Modify(1, 1, n, l, r - cnt1, 0);
			if (r - cnt1 + 1 <= r) T.Modify(1, 1, n, r - cnt1 + 1, r, 1);
		}
		else {
			if (l <= l + cnt1 - 1) T.Modify(1, 1, n, l, l + cnt1 - 1, 1);
			if (l + cnt1 <= r) T.Modify(1, 1, n, l + cnt1, r, 0);
		}
	}
	return T.Query1(1, 1, n, q, q) == 1;
}
void Solve() {
	cin >> n >> m;
	rep(i, 1, n) cin >> a[i];
	rep(i, 1, m) cin >> op[i].opt >> op[i].l >> op[i].r;
	cin >> q;
	int l = 1, r = n, ans;
	while (l <= r) {
		int mid = (l + r) >> 1;
		if (Check(mid)) l = mid + 1, ans = mid;
		else r = mid - 1;
	}
	cout << ans;
}
int main() {
	//	freopen(".in", "r", stdin);
	//	freopen(".out", "w", stdout);
	int t = 1;
	for (/*cin >> t*/; t--;)
		Solve();
	return 0;
}

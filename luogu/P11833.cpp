//[省选联考 2025] 推箱子
#include <bits/stdc++.h>

#define tplTp template<typename Tp>
#define tplT1T2 template<typename T1, typename T2>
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
struct NoSync { NoSync() { cin.tie(nullptr)->sync_with_stdio(false); } } _;

using std::max;
using std::min;
tplT1T2 il void Max(T1 &x, T2 y) { if (y > x) x = y; }
tplT1T2 il void Min(T1 &x, T2 y) { if (y < x) x = y; }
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
	il istream &operator >> (istream &is, lll &x) { str s; is >> s; x = 0; bool neg = false; for (char c : s) if (c == '-') neg = true; else x = x * 10 + (c - '0'); if (neg) x = -x; return is; }
il ostream &operator << (ostream &os, lll x) { if (x < 0) os << '-', x = -x; static char buf[40]; int pos = 0; do buf[pos++] = (x % 10) + '0', x /= 10; while (x > 0); while (pos > 0) os << buf[--pos]; return os; }
il istream &operator >> (istream &is, ulll &x) { str s; is >> s; x = 0; for (char c : s) x = x * 10 + (c - '0'); return is; }
il ostream &operator << (ostream &os, ulll x) { static char buf[40]; int pos = 0; do buf[pos++] = '0' + (x % 10), x /= 10; while (x > 0); while (pos > 0) os << buf[--pos]; return os; }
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
#define LOCAL
namespace FastIO {
#if defined(ONLINE_JUDGE) || !defined(LOCAL)
constexpr static size_t ISZ = 1 << 20, OSZ = 1 << 20;
char ibuf[ISZ], *pin1 = ibuf, *pin2 = ibuf, obuf[OSZ], *pout = obuf;
il char GetChar() { if (pin1 == pin2) { pin2 = (pin1 = ibuf) + fread(ibuf, 1, ISZ, stdin); if (pin1 == pin2) return EOF; } return *pin1++; }
il void Flush() { if (pout != obuf) { fwrite(obuf, 1, pout - obuf, stdout); pout = obuf; } }
il void PutChar(const char ch) { if (pout == obuf + OSZ) Flush(); *pout++ = ch; }
#define gc() GetChar()
#define pc(x) PutChar(x)
#else
#define gc() getchar()
#define pc(x) putchar(x)
#endif // ONLINE_JUDGE || !LOCAL
uint precision = 6, pow10[10] = {1, 10, 100, 1000, 10000, 100000, 1000000, 10000000, 100000000, 1000000000};
tplTp il bool Read(Tp &x) { int f = 1; char ch = gc(); for (; !isdigit(ch) && ch != EOF; ch = gc()) if (ch == '-') f = -1; if (ch == EOF) return false; for (x = 0; isdigit(ch); ch = gc()) x = x * 10 + (ch - '0'); return x *= f, true; }
tplTp il void Write(Tp x) {
	if (std::is_signed<Tp>::value) {
		using UxType = typename std::conditional < std::is_same<Tp, int>::value, uint, typename std::conditional < std::is_same<Tp, ll>::value, ull, typename std::conditional <
		               #ifdef __SIZEOF_INT128__
		               std::is_same<Tp, lll>::value, ulll,
		               #endif
		               ull >::type >::type >::type;
		UxType ux; if (x < 0) pc('-'), ux = -(UxType)x; else ux = x; char buf[40]; short pos = 0; do buf[pos++] = ux % 10 + '0', ux /= 10; while (ux); while (pos) pc(buf[--pos]);
	}
	else { char buf[40]; short pos = 0; do buf[pos++] = x % 10 + '0', x /= 10; while (x); while (pos) pc(buf[--pos]); }
}
il bool Read(char &ch) { while (ch = gc(), isspace(ch) && ch != EOF); return ch != EOF; }
il void Write(const char ch) { pc(ch); }
il int Read(char *s) { char ch; if (!Read(ch)) return -1; int len = 0; for (; !isspace(ch) && ch != EOF; ch = gc()) * s++ = ch, len++; *s = '\0'; return len; }
il void Write(char *s) { while (*s) pc(*s++); }
il void Write(const char *s) { while (*s) pc(*s++); }
il bool Read(str &s) { s.clear(); char ch; if (!Read(ch)) return false; for (; !isspace(ch) && ch != EOF; ch = gc()) s += ch; return true; }
il void Write(const str &s) { for (char ch : s) pc(ch); }
il bool Read(bool &b) { char ch; if (!Read(ch)) return false; return b = (ch != '0'), true; }
il void Write(bool b) { pc(b ? '1' : '0'); }
il bool Read(db &x) { int f = 1; char ch = gc(); for (; !isdigit(ch) && ch != EOF; ch = gc()) if (ch == '-') f = -1; if (ch == EOF) return false; for (x = 0; isdigit(ch); ch = gc()) x = x * 10 + (ch - '0'); if (ch != '.') return x *= f, true; db y = 1; for (ch = gc(); isdigit(ch); ch = gc()) y /= 10, x += y * (ch - '0'); return x *= f, true; }
il void Write(db x) { if (x < 0) pc('-'), x = -x; if (!precision) { Write(ull((x - (ull)x) >= 0.5 ? x + 1 : x)); return; } ull xx = x; db y = (x - xx) * pow10[precision] + 1e-9; ull yy = ull(y + 0.5); if (yy == pow10[precision]) ++xx, yy = 0; Write(xx), pc('.'); for (int j = precision - 1; ~j; --j) pc('0' + yy / pow10[j] % 10); }
il bool Read(ld &x) { int f = 1; char ch = gc(); for (; !isdigit(ch) && ch != EOF; ch = gc()) if (ch == '-') f = -1; if (ch == EOF) return false; for (x = 0; isdigit(ch); ch = gc()) x = x * 10 + (ch - '0'); if (ch != '.') return x *= f, true; ld y = 1; for (ch = gc(); isdigit(ch); ch = gc()) y /= 10, x += y * (ch - '0'); return x *= f, true; }
il void Write(ld x) { if (x < 0) pc('-'), x = -x; if (!precision) { Write(ull((x - (ull)x) >= 0.5 ? x + 1 : x)); return; } ull xx = x; ld y = (x - xx) * pow10[precision] + 1e-12; ull yy = ull(y + 0.5); if (yy == pow10[precision]) ++xx, yy = 0; Write(xx), pc('.'); for (int j = precision - 1; ~j; --j) pc('0' + yy / pow10[j] % 10); }
template<typename T1, typename ...T2> il int Read(T1 &x, T2 &...y) { return Read(x) + Read(y...); }
tplTp il Tp Read() { Tp a; Read(a); return a; }
#undef gc
#undef pc
struct QIO {
	bool flag = 1;
	~QIO() {
		#if defined(ONLINE_JUDGE) || !defined(LOCAL)
		Flush();
		#endif
	}
	void SetPrecision(int x) { if (x > 9) throw std::runtime_error("Precision too high!"); if (x < 0) throw std::runtime_error("Precision too low!"); precision = x; }
	operator bool() const { return flag; }
} io;
il QIO &operator >> (QIO &io, char *b) { return io.flag &= Read(b), io; }
tplTp il QIO &operator >> (QIO &io, Tp &b) { return io.flag &= Read(b), io; }
tplTp il QIO &operator << (QIO &io, Tp b) { return Write(b), io; }
#define cin FastIO::io
#define cout FastIO::io
} // namespace FastIO

} using namespace Rich;

#ifdef Rich1
#include "Debug.h"
#else
#define DBG(...)
#define DBGARR(x, l, r)
#endif
//#define int ll
//#define double ld

const int MAXN = 2e5 + 10;
int n;
struct Box {
	int a, b, id;
	ll t;
	bool operator < (const Box &oth) const {
		return t < oth.t;
	}
} b[MAXN];
struct Seg {
#define ls (p << 1)
#define rs (p << 1 | 1)
#define mid ((l + r) >> 1)
#define lson ls, l, mid
#define rson rs, mid + 1, r
	struct Node {
		ll maxn, minn;// p[i] - i 的最大值
		ll sum;
		ll cov;
		Node operator + (const Node &oth) {
			Node res;
			res.maxn = max(maxn, oth.maxn);
			res.minn = min(minn, oth.minn);
			res.sum = sum + oth.sum;
			res.cov = -inf;
			return res;
		}
	} t[MAXN << 2];
	void BuildTree(int p, int l, int r) {
		if (l == r) {
			if (l == 0) t[p] = {-inf, -inf, -inf, -inf};
			else if (l > n) t[p] = {inf, inf, inf, -inf};
			else {
				t[p].maxn = t[p].minn = t[p].sum = b[l].a - l;
				t[p].cov = -inf;
			}
			return;
		}
		BuildTree(lson), BuildTree(rson);
		t[p] = t[ls] + t[rs];
	}
	void Cov(int p, int l, int r, ll v) {
		t[p].maxn = t[p].minn = v;
		t[p].sum = (ll)(r - l + 1) * v;
		t[p].cov = v;
	}
	void PushDown(int p, int l, int r) {
		if (t[p].cov != -inf) {
			Cov(lson, t[p].cov);
			Cov(rson, t[p].cov);
			t[p].cov = -inf;
		}
	}
	void Modify(int p, int l, int r, int x, int y, ll v) {
		if (x <= l && r <= y) {
			Cov(p, l, r, v);
			return;
		}
		PushDown(p, l, r);
		if (x <= mid) Modify(lson, x, y, v);
		if (y > mid) Modify(rson, x, y, v);
		t[p] = t[ls] + t[rs];
	}
	Node Query(int p, int l, int r, int x, int y) {
		if (x <= l && r <= y) return t[p];
		PushDown(p, l, r);
		if (y <= mid) return Query(lson, x, y);
		if (x > mid) return Query(rson, x, y);
		return Query(lson, x, y) + Query(rson, x, y);
	}
	int FindFirLar(int p, int l, int r, int x) { // 第一个大于等于 x 的位置
		if (l == r) return l;
		PushDown(p, l, r);
		if (x <= t[rs].minn) return FindFirLar(lson, x);
		else return FindFirLar(rson, x);
	}
	int FindFirLow(int p, int l, int r, int x) { // 第一个小于等于 x 的位置
		if (l == r) return l;
		PushDown(p, l, r);
		if (t[ls].maxn > x) return FindFirLow(lson, x);
		else return FindFirLow(rson, x);
	}
} T;
void Solve() {
	cin >> n;
	rep(i, 1, n) cin >> b[i].a >> b[i].b >> b[i].t, b[i].id = i;
	T.BuildTree(1, 0, n + 1);
	sort(b + 1, b + n + 1);
	ll tim = 0;
	rep(i, 1, n) {
		int id = b[i].id;
		int pi = T.Query(1, 0, n + 1, id, id).sum + id;
		if (pi == b[i].b) {
			if (tim > b[i].t) {
				cout << "No\n"; return;
			}
		}
		if (b[i].b < pi) {
			int L = T.FindFirLar(1, 0, n + 1, b[i].b - id + 1); // > (b[i].b + id)
			int R = id - L - 1;
			ll sum1 = T.Query(1, 0, n + 1, L + 1, id).sum + (ll)(L + 1 + id) * (id - L) / 2;
			ll sum2 = (ll)(b[i].b + b[i].b - R) * (R + 1) / 2;
			tim += sum1 - sum2;
			if (b[i].t < tim) {
				cout << "No\n";
				return;
			}
			T.Modify(1, 0, n + 1, L + 1, id, b[i].b - id);
		}
		if (pi < b[i].b) {
			int L = T.FindFirLow(1, 0, n + 1, b[i].b - id - 1); // < (b[i].b - id)
			int R = L - id - 1;
			ll sum1 = T.Query(1, 0, n + 1, id, L - 1).sum + (ll)(L - 1 + id) * (L - id) / 2;
			ll sum2 = (ll)(b[i].b + b[i].b + R) * (R + 1) / 2;
			tim += sum2 - sum1;
			if (b[i].t < tim) {
				cout << "No\n";
				return;
			}
			T.Modify(1, 0, n + 1, id, L - 1, b[i].b - id);
		}
	}
	cout << "Yes\n";
}
void Clear() {
	Mem(T.t, 0);
}
int main() {
	//	freopen(".in", "r", stdin);
	//	freopen(".out", "w", stdout);
	//	PreDo();
	int c, t = 1;
	for (cin >> c >> t; t--;) {
		Solve();
		Clear();
	}
	return 0;
}

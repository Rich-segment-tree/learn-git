//[国家集训队] Crash的数字表格 / JZPTAB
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
using uint = unsigned int;
using db = double;
using ld = long double;
using str = std::string;
#ifdef __SIZEOF_INT128__
using lll = __int128;
using ulll = unsigned __int128;
istream &operator >> (istream &is, lll &x) {
	str s; is >> s;
	x = 0; bool neg = false;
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
	static char buf[40];
	int pos = 0;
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
constexpr static int P = 20101009;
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
	assert((g == 1) && "Inverse error: gcd(a, p) != 1");
	return (x % p + p) % p;
}

template<const uint p, const bool Primep = true>
class Modint {
  private:
	uint val;
	static umap<uint, uint> invcache;
	static vec<uint> inv; static uint range;
	static constexpr Modint NewModint(uint x) { Modint res; res.val = x; return res; }
	static constexpr uint Mod(ll x) {
		if (0 <= x && x < p) return x;
		if (-p <= x && x < 0) return x + p;
		x %= p; return x < 0 ? x + p : x;
	}
	static constexpr uint Qinv(uint a) {
		a = Mod(a);
		assert((a != 0) && "Inverse of 0 is undefined.");
		if (a <= range) return inv[a];
		return invcache[a] ? invcache[a] : (invcache[a] = Inv(a, Primep, p));
	}
  public:
	constexpr Modint() : val(0) {}
	constexpr Modint(int x) : val(Mod(x)) {}
	constexpr Modint(ll x) : val(Mod(x)) {}
	constexpr Modint(const Modint &x) = default;
	static constexpr void Reserve(uint n) {
		if (n <= range) return;
		inv.resize(n + 1); inv[1] = 1;
		uint st = range + 1; if (st < 2) st = 2;
		for (uint i = st; i <= n; ++i) inv[i] = (ull)(p - p / i) * inv[p % i] % p;
		range = n;
	}
	Modint &operator = (int x) { val = Mod(x); return *this; }
	Modint &operator = (ll x) { val = Mod(x); return *this; }
	Modint &operator = (const Modint &x) = default;
	constexpr Modint operator - () const { return NewModint(val == 0 ? 0 : p - val); }
	constexpr Modint operator + (const Modint &x) const {
		uint res = val + x.val;
		return NewModint(res >= p ? res - p : res);
	}
	constexpr Modint operator - (const Modint &x) const {
		ll res = (ll)val - x.val;
		return NewModint(res < 0 ? res + p : res);
	}
	constexpr Modint operator * (const Modint &x) const {
		if (val == 0 || x.val == 0) return NewModint(0);
		ull res = (ull)val * x.val;
		return NewModint(res >= p ? res % p : res);
	}
	constexpr Modint operator / (const Modint &x) const {
		assert((x.val != 0) && "Modint divided by 0.");
		if (val == 0 || x.val == 1) return *this;
		if (val == 1) return NewModint(Qinv(x.val));
		ull res = (ull)val * Qinv(x.val);
		return NewModint(res >= p ? res % p : res);
	}
	Modint &operator += (const Modint &x) { return *this = *this + x; }
	Modint &operator -= (const Modint &x) { return *this = *this - x; }
	Modint &operator *= (const Modint &x) { return *this = *this * x; }
	Modint &operator /= (const Modint &x) { return *this = *this / x; }
	Modint &operator ++ () { if (++val == p) val = 0; return *this; }
	Modint &operator -- () { if (val == 0) val = p - 1; else --val; return *this; }
	Modint operator ++ (int) { Modint tmp = *this; ++*this; return tmp; }
	Modint operator -- (int) { Modint tmp = *this; --*this; return tmp; }
	friend istream &operator >> (istream &is, Modint &x) { ll tmp; is >> tmp; x.val = x.Mod(tmp); return is; }
	friend ostream &operator << (ostream &os, const Modint &x) { return os << x.val; }
};
template<const uint p, const bool Primep> typename Rich::umap<uint, uint> Rich::Modint<p, Primep>::invcache(1024);
template<const uint p, const bool Primep> typename Rich::vec<uint> Rich::Modint<p, Primep>::inv;
template<const uint p, const bool Primep> uint Rich::Modint<p, Primep>::range = 0;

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
tplTp il int CountBit(Tp x) {
	int res = 0;
	for (; x; ++res) x &= (x - 1);
	return res;
}
using mint = Modint<P, PrimeP>;
} using namespace Rich;

#ifdef Rich1
#include "Debug.h"
#else
#define DBG(...)
#define DBGARR(x, l, r)
#endif
//#define int ll
//#define double ld

const int MAXN = 1e7 + 5;
int prime[MAXN], cnt;
bool isprime[MAXN];
int mu[MAXN];
mint f[MAXN];
void PreDo(int n = MAXN - 5) {
	rep(i, 2, n) isprime[i] = 1;
	cnt = 0;
	isprime[1] = 1, mu[1] = 1, f[1] = 1;
	rep(i, 2, n) {
		if (isprime[i]) prime[++cnt] = i, f[i] = (P + 1 - i);
		for (int j = 1; j <= cnt && (ll)i * prime[j] <= n; ++j) {
			isprime[i * prime[j]] = 0;
			if (i % prime[j] == 0) {
				//	mu[i * prime[j]] = 0;
				f[i * prime[j]] = f[i];
				break;
			}
			//	mu[i * prime[j]] = -mu[i];
			f[i * prime[j]] = f[i] * f[prime[j]];
		}
	}
	//	rep (i, 1, n) {
	//	rep2 (j, i, n, i) {
	//	f[j] += i * mu[i];
	//	}
	//	}
	rep(i, 1, n) {
		f[i] = f[i] * i;
		f[i] += f[i - 1];
	}
}
int n, m;
mint ans;
int calc(int n) {
	return (ll)n * (n + 1) % P * 10050505 % P;
}
void Solve() {
	cin >> n >> m;
	int up = min(n, m);
	//	rep (T, 1, up) {
	//	mint res = T;
	//	res *= f[T];
	//	res *= calc(n / T);
	//	res *= calc(m / T);
	//	ans += res;
	//	}
	for (int l = 1, r; l <= up; l = r + 1) {
		r = min({up, n / (n / l), m / (m / l)});
		ans += (f[r] - f[l - 1]) * calc(n / l) * calc(m / l);
	}
	cout << ans;
}
bool ed;
int main() {
	//	freopen(".in", "r", stdin);
	//	freopen(".out", "w", stdout);
	//	cerr << (&st - &ed) / 1024.0 / 1024.0 << "MB\n";
	PreDo(); int t = 1;
	for (/*cin >> t*/; t--;)
		Solve();
	return 0;
}

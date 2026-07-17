//[清华集训 2012] 模积和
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
constexpr static int P = 19940417, inv2 = 9970209, inv6 = 3323403;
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

ll n, m;
ll calc(ll up, ll n) {
	// \sum_{i = 1}^up i * (n / i)
	ll res = 0;
	for (ll l = 1, r; l <= up; l = r + 1) {
		r = min(up, n / (n / l));
		res += (r - l + 1) * (l + r) % P * inv2 % P * (n / l) % P;
		res %= P;
	}
	return res;
}
ll pingfanghe(ll n) {
	return n * (n + 1) % P * (2 * n + 1) % P * inv6 % P;
}
ll calc(ll up, ll n, ll m) {
	// \sum_{i = 1}^up i^2 * (n / i) * (m / i)
	ll res = 0;
	for (ll l = 1, r; l <= up; l = r + 1) {
		r = min({up, n / (n / l), m / (m / l)});
		res += (n / l) * (m / l) % P * (pingfanghe(r) - pingfanghe(l - 1)) % P;
		res %= P;
	}
	return (res + P) % P;
}
void Solve() {
	cin >> n >> m;
	auto ret = (n * n % P - calc(n, n)) * (m * m % P - calc(m, m)) % P;
	ret = (ret + P) % P;
	ll up = min(n, m);
	auto res = up * n % P * m % P - n * calc(up, m) % P - m * calc(up, n) % P + calc(up, n, m);
	res %= P;
	cout << (ret - res + P) % P;
}
bool ed;

int main() {
	// freopen(".in", "r", stdin);
	// freopen(".out", "w", stdout);
	// cerr << (&st - &ed) / 1024.0 / 1024.0 << "MB\n";
	int t = 1;
	for (/*cin >> t*/; t--;)
		Solve();
	return 0;
}
/*
3 4
1

123456 654321
116430
*/

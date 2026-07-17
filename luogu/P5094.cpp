// [USACO04OPEN] MooFest G 加强版
#include <bits/stdc++.h>
using std::cin;
using std::cout;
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
// #define int ll
// #define double ldb
const int MAXN = 5e4 + 10;
int n;
struct Cow {
	int x, v;
} c[MAXN];
template<typename Tp> Tp LowBit(Tp x) { return x & -x; }
template<typename Tp, const int N>
class BinaryIndexTree {
  private:
	Tp t[N];
  public:
	BinaryIndexTree() { Clear(); }
	void Clear() { Mem(t, 0); }
	void Add(int p, Tp v) {
		while (p <= MAXN - 10)
			t[p] += v, p += LowBit(p);
	}
	Tp Sum(int p) {
		Tp res = 0;
		while (p)
			res += t[p], p -= LowBit(p);
		return res;
	}
	Tp Query(int l, int r) {
		return Sum(r) - Sum(l - 1);
	}
};
BinaryIndexTree<ll, MAXN> T, T1;
ll ans;
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n;
	rep(i, 1, n) cin >> c[i].v >> c[i].x;
	std::sort(c + 1, c + n + 1, [](Cow a, Cow b) { return a.v < b.v; });
	rep(i, 1, n) {
		ll cnt = T1.Query(1, c[i].x - 1);
		ll sum = T.Query(1, c[i].x - 1);
		ans += c[i].v * (cnt * c[i].x - sum);
		cnt = T1.Query(c[i].x + 1, MAXN - 10);
		sum = T.Query(c[i].x + 1, MAXN - 10);
		ans += c[i].v * (sum - cnt * c[i].x);
		T.Add(c[i].x, c[i].x);
		T1.Add(c[i].x, 1);
	}
	cout << ans;
	return 0;
}

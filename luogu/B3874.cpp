//[GESP202309 六级] 小杨的握手问题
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
const int MAXN = 3e5 + 10;
int n;
template<typename Tp> Tp Lowbit(Tp x) { return x & -x; }
template<typename Tp, const int N>
class BinaryIndexTree {
  private:
	Tp t[N];
  public:
	BinaryIndexTree() { Clear(); }
	void Clear() { Mem(t, 0); }
	void Add(int p, Tp v) {
		while (p <= n)
			t[p] += v, p += Lowbit(p);
	}
	Tp Query(int p) {
		Tp res = 0;
		while (p)
			res += t[p], p -= Lowbit(p);
		return res;
	}
};
BinaryIndexTree<int, MAXN> T;
ll ans;
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n;
	rep(i, 1, n) {
		int a;
		cin >> a;
		++a;
		ans += T.Query(a);
		T.Add(a, 1);
	}
	cout << ans;
	return 0;
}

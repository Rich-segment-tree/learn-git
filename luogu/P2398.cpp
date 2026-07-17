//GCD SUM
#include <bits/stdc++.h>
using std::cin;
using std::cout;
using std::cerr;
using std::max;
using std::min;
using std::swap;
using std::sort;
using std::unique;
using std::lower_bound;
using std::upper_bound;

#define tplTp template<typename Tp>
#define tplTpArgs template<typename Tp, typename Args>
#define tplKV template<typename Key, typename Value>
using ll = long long;
using ull = unsigned long long;
// using lll = __int128;
using db = double;
using ldb = long double;
using str = std::string;
using pii = std::pair<int, int>;
using pll = std::pair<ll, ll>;
tplTp using vec = std::vector<Tp>;
tplTp using que = std::queue<Tp>;
tplTp using maxheap = std::priority_queue<Tp>;
tplTp using minheap = std::priority_queue<Tp, vec<Tp>, std::greater<Tp> >;
using std::deque;
using std::stack;
using std::map;
tplKV using umap = std::unordered_map<Key, Value>;
using std::set;
tplTp using uset = std::unordered_set<Tp>;
using std::bitset;
using Edge = pii;
using Graph = vec<vec<Edge> >;
using Tree = Graph;
constexpr int inf = 0x3f3f3f3f;
constexpr ll INF = 0x3f3f3f3f3f3f3f3fll;

#define rep(i, a, b) for (int i = (a); i <= (b); ++i)
#define pre(i, a, b) for (int i = (a); i >= (b); --i)
#define per(i, x) for (auto &i : x)
#define iter(i, x) for (auto i = x.begin(); i != x.end(); ++i)
#define ft first
#define sd second
#define Mem(a, b) memset(a, b, sizeof a)
#define il inline

tplTpArgs il void Max(Tp &x, Args y) { if (y > x) x = y; }
tplTpArgs il void Min(Tp &x, Args y) { if (y < x) x = y; }
constexpr int P = 1e9 + 7;
tplTpArgs il void ModAdd(Tp &x, Args y) { x += y; if (x >= P) x -= P; if (x < 0) x += P; }
tplTpArgs il void ModSub(Tp &x, Args y) { x -= y; if (x < 0) x += P; }
// #define int ll
// #define double ldb

const int MAXN = 1e5 + 5;
bool isprime[MAXN];
int cnt, prime[MAXN], phi[MAXN];
void PreDo(int n = MAXN - 5) {
	cnt = 0;
	rep(i, 2, n) isprime[i] = 1;
	isprime[1] = 0;
	phi[1] = 1;
	rep(i, 2, n) {
		if (isprime[i]) prime[++cnt] = i, phi[i] = i - 1;
		for (int j = 1; j <= cnt && i * prime[j] <= n; ++j) {
			isprime[i * prime[j]] = 0;
			if (i % prime[j] == 0) {
				phi[i * prime[j]] = phi[i] * prime[j];
				break;
			}
			phi[i * prime[j]] = phi[i] * phi[prime[j]];
		}
	}
}
int n;
void Init() {
}
void Solve() {
	cin >> n;
	ll ans = 0;
	rep(d, 1, n)
	ans += 1ll * phi[d] * (n / d) * (n / d);
	cout << ans;
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	//	freopen(".in", "r", stdin);
	//	freopen(".out", "w", stdout);
	PreDo(); int t = 1;
	for (/*cin >> t*/; t--;) {
		//	Init();
		Solve();
	}
	return 0;
}

//[SDOI2015] 约数个数和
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

const int MAXN = 5e4 + 5;
bool isprime[MAXN];
int cnt, prime[MAXN], mu[MAXN];
int premu[MAXN];
int g[MAXN];
int ans[MAXN];
int calc(int n) { // \sum_{i = 1}^n n/i
	int res = 0;
	for (int l = 1, r; l <= n; l = r + 1) {
		r = min(n, n / (n / l));
		res += (r - l + 1) * (n / l);
	}
	return res;
}
void PreDo(int n = MAXN - 5) {
	rep(i, 2, n) isprime[i] = 1;
	cnt = 0;
	isprime[1] = 0;
	mu[1] = 1;
	rep(i, 2, n) {
		if (isprime[i]) prime[++cnt] = i, mu[i] = -1;
		for (int j = 1; j <= cnt && i * prime[j] <= n; ++j) {
			isprime[i * prime[j]] = 0;
			if (i % prime[j] == 0) {
				mu[i * prime[j]] = 0;
				break;
			}
			mu[i * prime[j]] = -mu[i];
		}
	}
	rep(i, 1, n)
	premu[i] = premu[i - 1] + mu[i], g[i] = calc(i);
}
int n, m;

void Init() {
}
void Solve() {
	cin >> n >> m;
	ll res = 0;
	int up = min(n, m);
	//	rep (d, 1, up)
	//	res += 1ll * mu[d] * g[n / d] * g[m / d];
	for (int l = 1, r; l <= up; l = r + 1) {
		r = min({up, n / (n / l), m / (m / l)});
		res += 1ll * (premu[r] - premu[l - 1]) * g[n / l] * g[m / l];
	}
	cout << res << '\n';
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	//	freopen(".in", "r", stdin);
	//	freopen(".out", "w", stdout);
	PreDo(); int t = 1;
	for (cin >> t; t--;) {
		//	Init();
		Solve();
	}
	return 0;
}


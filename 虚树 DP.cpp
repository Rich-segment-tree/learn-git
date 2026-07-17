// [SDOI2011] 消耗战 /【模板】虚树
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

const int MAXN = 2.5e5 + 5, MAXM = 5e5 + 5, MAXK = 5e5 + 5;
vec<pii> g[MAXN];
int fa[MAXN][20], dis[MAXN][20], dep[MAXN];
int dfn[MAXN], timestamp;
void Dfs(int u, int f, int lstdis) {
	dfn[u] = ++timestamp;
	dep[u] = dep[f] + 1;
	fa[u][0] = f;
	dis[u][0] = lstdis;
	rep(s, 1, 19) {
		fa[u][s] = fa[fa[u][s - 1]][s - 1];
		dis[u][s] = min(dis[u][s - 1], dis[fa[u][s - 1]][s - 1]);
	}
	for (auto tmp : g[u]) {
		int v = tmp.ft, w = tmp.sd;
		if (v == f) continue;
		Dfs(v, u, w);
	}
}
int Lca(int x, int y) {
	if (x == y) return x;
	if (dep[x] < dep[y]) swap(x, y);
	pre(s, 19, 0) if (dep[fa[x][s]] >= dep[y]) x = fa[x][s];
	if (x == y) return x;
	pre(s, 19, 0) if (fa[x][s] != fa[y][s]) x = fa[x][s], y = fa[y][s];
	return fa[x][0];
}
int Dis(int lca, int x) {
	int res = inf;
	pre(s, 19, 0) {
		if (dep[fa[x][s]] >= dep[lca])
			Min(res, dis[x][s]), x = fa[x][s];
	}
	return res;
}
vec<pii> g1[MAXN];
int n, m, q;
bool key[MAXN];
vec<int> a; // 存储虚树上的点
void BuildVirtualTree(vec<int> &h) { // 存储关键点
	auto cmp = [&](int x, int y)->bool {
		return dfn[x] < dfn[y];
	};
	sort(h.begin(), h.end(), cmp);
	int len = h.size();
	rep(i, 0, len - 2) {
		a.push_back(h[i]);
		a.push_back(Lca(h[i], h[i + 1]));
	}
	a.push_back(h[len - 1]);
	a.push_back(1);
	sort(a.begin(), a.end(), cmp);
	a.erase(unique(a.begin(), a.end()), a.end());
	len = a.size();
	rep(i, 0, len - 2) {
		int u = a[i], v = a[i + 1];
		int lca = Lca(u, v), w = Dis(lca, v);
		g1[lca].push_back({v, w});
	}
}
ll dp[MAXN];
void DP(int u) {
	for (auto tmp : g1[u]) {
		int v = tmp.ft, w = tmp.sd;
		DP(v);
		if (key[v]) dp[u] += w;
		else dp[u] += min(dp[v], (ll)w);
	}
}
void Clear() {
	int len = a.size();
	rep(i, 0, len - 1) g1[a[i]].clear(), dp[a[i]] = 0;
	a.clear();
}
void Solve() {
	cin >> n;
	rep(i, 1, n - 1) {
		int u, v, w;
		cin >> u >> v >> w;
		g[u].push_back({v, w});
		g[v].push_back({u, w});
	}
	Dfs(1, 0, 0);
	cin >> m;
	while (m--) {
		int k; cin >> k;
		vec<int> h;
		rep(i, 1, k) {
			int x;
			cin >> x;
			key[x] = 1;
			h.push_back(x);
		}
		BuildVirtualTree(h);
		DP(a[0]);
		cout << dp[a[0]] << '\n';
		Clear();
		int len = h.size();
		rep(i, 0, len - 1) key[h[i]] = 0;
	}
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	//	freopen(".in", "r", stdin);
	//	freopen(".out", "w", stdout);
	int t = 1;
	for (/*cin >> t*/; t--;)
		Solve();
	return 0;
}


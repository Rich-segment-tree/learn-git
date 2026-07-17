//[USACO10HOL] Cow Politics G
#include <bits/stdc++.h>
using std::cin;
using std::cout;
using std::max;
using std::min;
using std::swap;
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
#define tplTp template<typename Tp>
#define il inline
#define cil constexpr inline
template<typename Tp, typename Args> void Max(Tp &x, Args y) { if (x < y) x = y; }
template<typename Tp, typename Args> void Min(Tp &x, Args y) { if (x > y) x = y; }
// #define int ll
// #define double ldb
const int MAXN = 2e5 + 10, MAXK = 1e5 + 10;
int n, k, a[MAXN];
int root;
template<typename Tp>
class ChainForwardStar {
  public:
	struct Edge {
		int v, nx;
		Tp w;
		Edge(int v_, int nx_, Tp w_): v(v_), nx(nx_), w(w_) {}
	};
	std::vector<int> h;
	std::vector<Edge> e;

	ChainForwardStar(int pt = 0, int ed = 0) { h.resize(pt, -1); e.reserve(ed); }
	void ResizePoint(int pt) { if (pt >= h.size()) h.resize(pt + 1, -1); }
	void ResizeEdge(int ed) { e.reserve(ed); }
	void Clear() { e.clear(); std::fill(h.begin(), h.end(), -1); }
	void AddEdge(int u, int v, Tp w = 1) {
		if (u >= h.size()) h.resize(u + 1, -1);
		if (v >= h.size()) h.resize(v + 1, -1);
		e.emplace_back(v, h[u], w); h[u] = e.size() - 1;
	}
	void AddEdgeUndirected(int u, int v, Tp w = 1) {
		AddEdge(u, v, w); AddEdge(v, u, w);
	}
	template<typename Func>
	void ForEach(int u, Func func) const {
		for (int i = h[u]; i != -1; i = e[i].nx)
			func(e[i].v, e[i].w);
	}
};
ChainForwardStar<int> C(MAXN, MAXN << 1);
int fa[MAXN][22], dep[MAXN];
int pos[MAXK], ans[MAXK];
void Dfs(int u, int f) {
	dep[u] = dep[f] + 1;
	if (dep[u] > dep[pos[a[u]]]) pos[a[u]] = u;
	fa[u][0] = f;
	rep(i, 1, 20) fa[u][i] = fa[fa[u][i - 1]][i - 1];
	for (int i = C.h[u]; i != -1; i = C.e[i].nx) {
		int v = C.e[i].v;
		if (v == f) continue;
		Dfs(v, u);
	}
}
int Lca(int x, int y) {
	if (x == y) return x;
	if (dep[x] < dep[y]) swap(x, y);
	pre(s, 20, 0) if (dep[fa[x][s]] >= dep[y]) x = fa[x][s];
	if (x == y) return x;
	pre(s, 20, 0) if (fa[x][s] != fa[y][s]) x = fa[x][s], y = fa[y][s];
	return fa[x][0];
}
int Dis(int x, int y) { return dep[x] + dep[y] - (dep[Lca(x, y)] << 1); }
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> k;
	rep(i, 1, n) {
		int x;
		cin >> a[i] >> x;
		if (x == 0) root = i;
		else C.AddEdgeUndirected(i, x);
	}
	Dfs(root, 0);
	rep(i, 1, n) {
		Max(ans[a[i]], Dis(pos[a[i]], i));
	}
	rep(i, 1, k) cout << ans[i] << '\n';
	return 0;
}
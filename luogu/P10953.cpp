//逃不掉的路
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
#define tplTp template<typename Tp>
#define il inline
#define cil constexpr inline
// #define int ll
// #define double ldb
const int MAXN = 1e5 + 10, MAXM = 2e5 + 10;
int n, m, q;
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
	void ResizePoint(int pt) { if (pt > h.size()) h.resize(pt, -1); }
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
ChainForwardStar<int> C(MAXN, MAXM << 1), C1(MAXN, MAXM << 1);
std::stack<int> stk;
int dfn[MAXN], low[MAXN], timestamp;
int bccid[MAXN], cnt;
void Tarjan(int u, int fae) {
	dfn[u] = low[u] = ++timestamp;
	stk.push(u);
	for (int i = C.h[u]; i != -1; i = C.e[i].nx) {
		int v = C.e[i].v;
		if (dfn[v] == 0) {
			Tarjan(v, i);
			low[u] = std::min(low[u], low[v]);
		}
		else if (i != (fae ^ 1))
			low[u] = std::min(low[u], dfn[v]);
	}
	if (dfn[u] == low[u]) {
		++cnt;
		int x;
		do {
			x = stk.top(); stk.pop();
			bccid[x] = cnt;
		} while (x != u);
	}
}
int depth[MAXN];
int fa[MAXN][22];
bool vis[MAXN];
void Dfs(int u, int f) {
	depth[u] = depth[f] + 1;
	fa[u][0] = f;
	vis[u] = true;
	rep(i, 1, 20) fa[u][i] = fa[fa[u][i - 1]][i - 1];
	C1.ForEach(u, [&](int v, int w) {
		if (v == f) return;
		if (!vis[v])
			Dfs(v, u);
	});
}
int Lca(int x, int y) {
	if (x == y) return x;
	if (depth[x] < depth[y]) std::swap(x, y);
	pre(s, 20, 0) if (depth[fa[x][s]] >= depth[y]) x = fa[x][s];
	if (x == y) return x;
	pre(s, 20, 0) if (fa[x][s] != fa[y][s]) x = fa[x][s], y = fa[y][s];
	return fa[x][0];
}
int Dis(int x, int y) {
	return depth[x] + depth[y] - (depth[Lca(x, y)] << 1);
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m;
	rep(i, 1, m) {
		int u, v;
		cin >> u >> v;
		C.AddEdgeUndirected(u, v);
	}
	rep(i, 1, n) if (dfn[i] == 0) Tarjan(i, -1);
	rep(u, 1, n) {
		C.ForEach(u, [&](int v, int w) {
			if (bccid[u] == bccid[v]) return;
			C1.AddEdgeUndirected(bccid[u], bccid[v]);
		});
	}
	Dfs(1, 0);
	cin >> q;
	while (q--) {
		int a, b;
		cin >> a >> b;
		a = bccid[a], b = bccid[b];
		cout << Dis(a, b) << '\n';
	}
	return 0;
}
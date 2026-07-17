//P4556 [Vani有约会] 雨天的尾巴 /【模板】线段树合并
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
const int MAXN = 1e5 + 10, MAXSEG = 7e6 + 10;
int n, m;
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
int fa[MAXN][21], dep[MAXN];
void DfsLca(int u, int f) {
	dep[u] = dep[f] + 1;
	fa[u][0] = f;
	rep(i, 1, 20) fa[u][i] = fa[fa[u][i - 1]][i - 1];
	C.ForEach(u, [&](int v, int w) {
		if (v == f) return;
		DfsLca(v, u);
	});
}
int Lca(int x, int y) {
	if (x == y) return x;
	if (dep[x] < dep[y]) swap(x, y);
	pre(s, 20, 0) if (dep[fa[x][s]] >= dep[y]) x = fa[x][s];
	if (x == y) return x;
	pre(s, 20, 0) if (fa[x][s] != fa[y][s]) x = fa[x][s], y = fa[y][s];
	return fa[x][0];
}
int cnt;
int rt[MAXN];
int sum[MAXSEG]; // 一个区间内发的最多的救济粮的次数
int res[MAXSEG]; // 一个区间内发的最多的救济粮
int ls[MAXSEG], rs[MAXSEG];
int ans[MAXN];
#define mid ((l + r) >> 1)
void PushUp(int p) {
	if (sum[ls[p]] < sum[rs[p]]) {
		sum[p] = sum[rs[p]];
		res[p] = res[rs[p]];
	}
	else {
		sum[p] = sum[ls[p]];
		res[p] = res[ls[p]];
	}
}
int Add(int p, int l, int r, int color, int val) {
	if (p == 0) p = ++cnt;
	if (l == r) {
		sum[p] += val;
		res[p] = color;
		return p;
	}
	if (color <= mid) ls[p] = Add(ls[p], l, mid, color, val);
	else rs[p] = Add(rs[p], mid + 1, r, color, val);
	PushUp(p);
	return p;
}
int Merge(int p1, int p2, int l, int r) {
	if (p1 == 0 || p2 == 0) return p1 | p2;
	if (l == r) {
		sum[p1] += sum[p2];
		return p1;
	}
	ls[p1] = Merge(ls[p1], ls[p2], l, mid);
	rs[p1] = Merge(rs[p1], rs[p2], mid + 1, r);
	PushUp(p1);
	return p1;
}
void Dfs(int u) {
	C.ForEach(u, [&](int v, int w) {
		if (v == fa[u][0]) return;
		Dfs(v);
		rt[u] = Merge(rt[u], rt[v], 1, 1e5);
	});
	if (sum[rt[u]] == 0) ans[u] = 0;
	else ans[u] = res[rt[u]];
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m;
	rep(i, 1, n - 1) {
		int a, b;
		cin >> a >> b;
		C.AddEdgeUndirected(a, b);
	}
	DfsLca(1, 0);
	while (m--) {
		int a, b, c;
		cin >> a >> b >> c;
		rt[a] = Add(rt[a], 1, 1e5, c, 1);
		rt[b] = Add(rt[b], 1, 1e5, c, 1);
		int t = Lca(a, b);
		rt[t] = Add(rt[t], 1, 1e5, c, -1);
		t = fa[t][0];
		rt[t] = Add(rt[t], 1, 1e5, c, -1);
	}
	Dfs(1);
	rep(i, 1, n) cout << ans[i] << '\n';
	return 0;
}
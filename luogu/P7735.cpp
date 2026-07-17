//[NOI2021] 轻重边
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
#define tplTpArgs template<typename Tp, typename Args>
#define il inline
#define cil constexpr inline
tplTpArgs il void Max(Tp &x, Args y) { if (x < y) x = y; }
tplTpArgs il void Min(Tp &x, Args y) { if (x > y) x = y; }
const ll P = 1e9 + 7;
tplTpArgs il void ModAdd(Tp &x, Args y) { x += y; if (x >= P) x -= P; if (x < 0) x += P; }
tplTpArgs il void ModSub(Tp &x, Args y) { x -= y; if (x < 0) x += P; }
tplTpArgs il void ModMul(Tp &x, Args y) { (x *= y) %= P; if (x < 0) x += P; }
// #define int ll
// #define double ldb
tplTp class ChainForwardStar {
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
const int MAXN = 1e5 + 10;
ChainForwardStar<int> C(MAXN, MAXN << 1);
int t, n, m;
int dep[MAXN], fa[MAXN], sz[MAXN], son[MAXN];
void Dfs1(int u, int f) {
	dep[u] = dep[f] + 1;
	fa[u] = f;
	sz[u] = 1;
	son[u] = 0;
	for (int i = C.h[u]; i != -1; i = C.e[i].nx) {
		int v = C.e[i].v;
		if (v == f) continue;
		Dfs1(v, u);
		sz[u] += sz[v];
		if (sz[v] > sz[son[u]]) son[u] = v;
	}
}
int top[MAXN], id[MAXN], cnt, dfn[MAXN];
void Dfs2(int u, int topf) {
	top[u] = topf;
	id[u] = ++cnt;
	dfn[cnt] = u;
	if (son[u] == 0) return;
	Dfs2(son[u], topf);
	for (int i = C.h[u]; i != -1; i = C.e[i].nx) {
		int v = C.e[i].v;
		if (v == son[u] || v == fa[u]) continue;
		Dfs2(v, v);
	}
}
class SegmentTree {
#define mid ((l + r) >> 1)
#define ls (p << 1)
#define rs (p << 1 | 1)
#define lson ls, l, mid
#define rson rs, mid + 1, r
  public:
	struct Node {
		int lc, rc;
		int tot; // 有多少个相邻的颜色相同
		int cov_tag;
		Node() { lc = -1, rc = -1, tot = 0, cov_tag = -1; }
		Node operator + (const Node &oth) {
			Node res;
			res.lc = (lc == -1) ? oth.lc : lc;
			res.rc = (oth.rc == -1) ? rc : oth.rc;
			res.tot = tot + oth.tot;
			if (rc != -1 && oth.lc != -1 && rc == oth.lc)
				res.tot++;
			res.cov_tag = -1;
			return res;
		}
	} t[MAXN << 2];
	void BuildTree(int p, int l, int r) {
		if (l == r) {
			t[p].lc = -1, t[p].rc = -1;
			t[p].tot = 0;
			t[p].cov_tag = -1;
			return;
		}
		BuildTree(lson);
		BuildTree(rson);
		t[p] = t[ls] + t[rs];
	}
	void Cov(int p, int l, int r, int v) {
		t[p].lc = t[p].rc = v;
		t[p].tot = (r > l) ? (r - l) : 0;
		t[p].cov_tag = v;
	}
	void PushDown(int p, int l, int r) {
		if (t[p].cov_tag != -1 && l != r) {
			Cov(lson, t[p].cov_tag);
			Cov(rson, t[p].cov_tag);
			t[p].cov_tag = -1;
		}
	}
	void Modify(int p, int l, int r, int x, int y, int v) {
		if (x <= l && r <= y) {
			Cov(p, l, r, v);
			return;
		}
		PushDown(p, l, r);
		if (x <= mid) Modify(lson, x, y, v);
		if (y > mid) Modify(rson, x, y, v);
		t[p] = t[ls] + t[rs];
	}
	Node Query(int p, int l, int r, int x, int y) {
		if (x <= l && r <= y) return t[p];
		PushDown(p, l, r);
		if (y <= mid) return Query(lson, x, y);
		if (x > mid) return Query(rson, x, y);
		return Query(lson, x, y) + Query(rson, x, y);
	}
#undef mid
#undef ls
#undef rs
#undef lson
#undef rson
} T;
void Change(int x, int y, int v) {
	while (top[x] != top[y]) {
		if (dep[top[x]] < dep[top[y]]) swap(x, y);
		T.Modify(1, 1, n, id[top[x]], id[x], v);
		x = fa[top[x]];
	}
	if (dep[x] > dep[y]) swap(x, y);
	T.Modify(1, 1, n, id[x], id[y], v);
}
int Lca(int x, int y) {
	while (top[x] != top[y]) {
		if (dep[top[x]] < dep[top[y]]) swap(x, y);
		x = fa[top[x]];
	}
	return dep[x] > dep[y] ? y : x;
}
int Query(int x, int y) {
	SegmentTree::Node ans1, ans2;
	int tt = Lca(x, y), t = tt;
	while (top[x] != top[t]) {
		if (dep[top[x]] < dep[top[t]]) swap(x, t);
		ans1 = T.Query(1, 1, n, id[top[x]], id[x]) + ans1;
		x = fa[top[x]];
	}
	if (dep[x] > dep[t]) swap(x, t);
	ans1 = T.Query(1, 1, n, id[x], id[t]) + ans1;
	t = tt;
	while (top[y] != top[t]) {
		if (dep[top[y]] < dep[top[t]]) swap(y, t);
		ans2 = T.Query(1, 1, n, id[top[y]], id[y]) + ans2;
		y = fa[top[y]];
	}
	if (dep[y] > dep[t]) swap(y, t);
	ans2 = T.Query(1, 1, n, id[y], id[t]) + ans2;
	return ans1.tot + ans2.tot;
}
void Clear() {
	C.Clear();
	Mem(dep, 0); Mem(fa, 0); Mem(sz, 0); Mem(son, 0);
	Mem(top, 0), Mem(id, 0), cnt = 0, Mem(dfn, 0);
	T.BuildTree(1, 1, n);
}
void Solve() {
	cin >> n >> m;
	Clear();
	rep(i, 1, n - 1) {
		int u, v;
		cin >> u >> v;
		C.AddEdgeUndirected(u, v);
	}
	Dfs1(1, 0);
	Dfs2(1, 1);
	rep(i, 1, m) {
		int opt, a, b;
		cin >> opt >> a >> b;
		if (opt == 1) Change(a, b, i);
		else cout << Query(a, b) << '\n';
	}
}
signed main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> t;
	while (t--) Solve();
	return 0;
}
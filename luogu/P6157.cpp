// 有趣的游戏
#include<bits/stdc++.h>
using std::cin; using std::cout;
constexpr int inf = 0x3f3f3f3f;
const int MAXN = 1e5 + 5;
int n, q;
int a[MAXN];
int dep[MAXN], fa[MAXN], sz[MAXN], son[MAXN];
int top[MAXN], dfn[MAXN], w[MAXN];
int timestamp;
template<typename T = int>
class ChainForwardStar {
	using weight_type = T;
	using size_type = std::size_t;
	using point_type = int;
	using edge_type = std::size_t;
public:
	static constexpr edge_type NONE = SIZE_MAX;
	struct Edge {
		edge_type nx;
		point_type v;
		weight_type w;
	};
	std::vector<edge_type> h;
	std::vector<Edge> e;
	constexpr ChainForwardStar(size_type pt = 0, size_type ed = 0) noexcept : h(pt, NONE) { if (ed > 0) e.reserve(ed); }
	void ResizePoint(size_type pt) noexcept { if (pt >= h.size()) h.resize(pt + 1, NONE); }
	void ResizeEdge(size_type ed) noexcept { if (ed > e.capacity()) e.reserve(ed); }
	void Resize(size_type pt, size_type ed) noexcept { ResizePoint(pt); ResizeEdge(ed); }
	void Clear() noexcept { e.clear(); std::fill(h.begin(), h.end(), NONE); }
	void AddEdge(point_type u, point_type v, weight_type w = 1) noexcept { if (u >= static_cast<point_type>(h.size()) || v >= static_cast<point_type>(h.size())) ResizePoint(static_cast<size_type>(std::max(u, v))); e.push_back({h[u], v, w}); h[u] = e.size() - 1; }
	void AddEdgeUndir(point_type u, point_type v, weight_type w = 1) noexcept { AddEdge(u, v, w); AddEdge(v, u, w); }
	template<typename Func>
	void ForEach(point_type u, Func func) const noexcept { for (edge_type i = h[u]; i != NONE; i = e[i].nx) func(e[i].v, e[i].w); }
};
template<typename T> constexpr typename ChainForwardStar<T>::edge_type ChainForwardStar<T>::NONE;
ChainForwardStar<> C;
struct Sgt {
#define mid ((l + r) >> 1)
#define ls (p << 1)
#define rs (p << 1 | 1)
#define lson ls, l, mid
#define rson rs, mid + 1, r
	struct Node {
		int mx, cmx; // 严格次大
		int p1, p2;
		Node() { mx = cmx = p1 = p2 = -inf; }
	} t[MAXN << 2];
	Node Merge(const Node &l, const Node &r) {
		Node res;
		res.mx = std::max(l.mx, r.mx);
		if (res.mx == l.mx) res.p1 = l.p1;
		else res.p1 = r.p1;
		auto Oper = [&](int x, int p) -> void {
			if (x != res.mx && x > res.cmx) res.cmx = x, res.p2 = p;
		};
		Oper(l.mx, l.p1); Oper(l.cmx, l.p2);
		Oper(r.mx, r.p1); Oper(r.cmx, r.p2);
		return res;
	}
	void PushUp(int p) { t[p] = Merge(t[ls], t[rs]); }
	void BuildTree(int p, int l, int r) {
		if (l == r) {
			t[p].mx = w[l];
			t[p].p1 = l;
			return;
		}
		BuildTree(lson); BuildTree(rson);
		PushUp(p);
	}
	void ModifyAdd(int p, int l, int r, int x, int v) {
		if (l == r) {
			t[p].mx += v;
			return;
		}
		if (x <= mid) ModifyAdd(lson, x, v);
		else ModifyAdd(rson, x, v);
		PushUp(p);
	}
	void ModifyCov(int p, int l, int r, int x, int v) {
		if (l == r) {
			t[p].mx = v;
			return;
		}
		if (x <= mid) ModifyCov(lson, x, v);
		else ModifyCov(rson, x, v);
		PushUp(p);
	}
	Node Query(int p, int l, int r, int x, int y) {
		if (x <= l && r <= y) return t[p];
		if (y <= mid) return Query(lson, x, y);
		if (x > mid) return Query(rson, x, y);
		return Merge(Query(lson, x, y), Query(rson, x, y));
	}
} T;

void Dfs1(int u, int f) {
	dep[u] = dep[f] + 1;
	fa[u] = f;
	sz[u] = 1;
	son[u] = 0;
	C.ForEach(u, [&](int v, int w) {
		if (v == f) return;
		Dfs1(v, u);
		sz[u] += sz[v];
		if (sz[v] > sz[son[u]]) son[u] = v;
	});
}
void Dfs2(int u, int topf) {
	dfn[u] = ++timestamp;
	w[dfn[u]] = a[u];
	top[u] = topf;
	if (son[u] != 0) Dfs2(son[u], topf);
	C.ForEach(u, [&](int v, int w) {
		if (v == fa[u] || v == son[u]) return;
		Dfs2(v, v);
	});
}
Sgt::Node Query(int x, int y) {
	Sgt::Node res;
	while (top[x] != top[y]) {
		if (dep[top[x]] < dep[top[y]]) std::swap(x, y);
		res = T.Merge(res, T.Query(1, 1, n, dfn[top[x]], dfn[x]));
		x = fa[top[x]];
	}
	if (dep[x] < dep[y]) std::swap(x, y);
	res = T.Merge(res, T.Query(1, 1, n, dfn[y], dfn[x]));
	return res;
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n;
	C.Resize(n, n << 1);
	for (int i = 1; i < n; ++i) {
		int a, b; cin >> a >> b;
		C.AddEdgeUndir(a, b);
	}
	for (int i = 1; i <= n; ++i) cin >> a[i];
	Dfs1(1, 0); Dfs2(1, 0);
	T.BuildTree(1, 1, n);
	cin >> q;
	while (q--) {
		int op, x, y; cin >> op >> x >> y;
		if (op == 0) {
			T.ModifyAdd(1, 1, n, dfn[x], y);
		}
		else {
			auto A = Query(x, y);
			if (A.cmx == -inf) {
				cout << -1 << '\n';
				continue;
			}
			T.ModifyCov(1, 1, n, A.p1, -inf);
			T.ModifyCov(1, 1, n, A.p2, -inf);
			auto B = T.Query(1, 1, n, 1, n);
			T.ModifyCov(1, 1, n, A.p1, A.mx);
			T.ModifyCov(1, 1, n, A.p2, A.cmx);
			cout << A.cmx << ' ' << B.cmx << '\n';
		}
	}
	return 0;
}

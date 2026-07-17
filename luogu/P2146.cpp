// [NOI2015] 软件包管理器
#include <bits/stdc++.h>
using std::cin; using std::cout;
const int MAXN = 1e5 + 5;
int n, q;
int dep[MAXN], fa[MAXN], sz[MAXN], son[MAXN];
int dfn[MAXN], top[MAXN], timestamp;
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
		int sum;
		int cov;
		Node() { sum = 0; cov = -1; }
	} t[MAXN << 2];
	static Node Merge(const Node &l, const Node &r) {
		Node res;
		res.sum = l.sum + r.sum;
		return res;
	}
	void PushUp(int p) { t[p] = Merge(t[ls], t[rs]); }
	void ApplyCov(int p, int l, int r, int v) {
		t[p].sum = (r - l + 1) * v;
		t[p].cov = v;
	}
	void PushDown(int p, int l, int r) {
		if (t[p].cov != -1) {
			ApplyCov(lson, t[p].cov);
			ApplyCov(rson, t[p].cov);
			t[p].cov = -1;
		}
	}
	void ModifyCov(int p, int l, int r, int x, int y, int v) {
		if (x <= l && r <= y) {
			ApplyCov(p, l, r, v);
			return;
		}
		PushDown(p, l, r);
		if (x <= mid) ModifyCov(lson, x, y, v);
		if (y > mid) ModifyCov(rson, x, y, v);
		PushUp(p);
	}
	Node Query(int p, int l, int r, int x, int y) {
		if (x <= l && r <= y) return t[p];
		PushDown(p, l, r);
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
	top[u] = topf;
	if (son[u]) Dfs2(son[u], topf);
	C.ForEach(u, [&](int v, int w) {
		if (v == fa[u] || v == son[u]) return;
		Dfs2(v, v);
	});
}
void ModifyPath(int x, int y, int v) {
	while (top[x] != top[y]) {
		if (dep[top[x]] < dep[top[y]]) std::swap(x, y);
		T.ModifyCov(1, 1, n, dfn[top[x]], dfn[x], v);
		x = fa[top[x]];
	}
	if (dep[x] > dep[y]) std::swap(x, y);
	T.ModifyCov(1, 1, n, dfn[x], dfn[y], v);
}
void ModifyTree(int x, int v) {
	T.ModifyCov(1, 1, n, dfn[x], dfn[x] + sz[x] - 1, v);
}
Sgt::Node QueryPath(int x, int y) {
	Sgt::Node res;
	while (top[x] != top[y]) {
		if (dep[top[x]] < dep[top[y]]) std::swap(x, y);
		res = Sgt::Merge(res, T.Query(1, 1, n, dfn[top[x]], dfn[x]));
		x = fa[top[x]];
	}
	if (dep[x] > dep[y]) std::swap(x, y);
	res = Sgt::Merge(res, T.Query(1, 1, n, dfn[x], dfn[y]));
	return res;
}
Sgt::Node QueryTree(int x) {
	return T.Query(1, 1, n, dfn[x], dfn[x] + sz[x] - 1);
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n;
	C.Resize(n, n << 1);
	for (int i = 1; i < n; ++i) {
		int x; cin >> x;
		C.AddEdgeUndir(i + 1, x + 1);
	}
	Dfs1(1, 0); Dfs2(1, 1);
	cin >> q;
	while (q--) {
		char s[15]; int x;
		cin >> s >> x;
		++x;
		if (s[0] == 'i') {
			auto A = QueryPath(1, x);
			ModifyPath(1, x, 1);
			auto B = QueryPath(1, x);
			cout << abs(A.sum - B.sum) << '\n';
		}
		else {
			auto A = QueryTree(x);
			ModifyTree(x, 0);
			cout << A.sum << '\n';
		}
	}
	return 0;
}

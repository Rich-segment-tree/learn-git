// [GXPC-S 2025] 花 / flower
#include <bits/stdc++.h>
using std::cin; using std::cout;
const int MAXN = 2e5 + 10;
int n, m;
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

ChainForwardStar<int> C;
int a[MAXN], dfn[MAXN], siz[MAXN];
int w[MAXN];
int timestamp;
void Dfs(int u, int f) {
	dfn[u] = ++timestamp;
	w[dfn[u]] = a[u];
	siz[u] = 1;
	C.ForEach(u, [&](int v, int w) {
		if (v == f) return;
		Dfs(v, u);
		siz[u] += siz[v];
	});
}
#define mid ((l + r) >> 1)
#define ls (p << 1)
#define rs (p << 1 | 1)
#define lson ls, l, mid
#define rson rs, mid + 1, r
struct Sgt {
	struct Node {
		int mx;
	} t[MAXN << 2];
	Node Merge(const Node &l, const Node &r) {
		Node res;
		res.mx = std::max(l.mx, r.mx);
		return res;
	}
	void BuildTree(int p, int l, int r) {
		if (l == r) {
			t[p].mx = w[l];
			return;
		}
		BuildTree(lson); BuildTree(rson);
		t[p] = Merge(t[ls], t[rs]);
	}
	void Modify(int p, int l, int r, int x, int w) {
		if (l == r) {
			t[p].mx = w;
			return;
		}
		if (x <= mid) Modify(lson, x, w);
		else Modify(rson, x, w);
		t[p] = Merge(t[ls], t[rs]);
	}
	Node Query(int p, int l, int r, int x, int y) {
		if (x <= l && r <= y) return t[p];
		if (y <= mid) return Query(lson, x, y);
		if (x > mid) return Query(rson, x, y);
		return Merge(Query(lson, x, y), Query(rson, x, y));
	}
} T;
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m;
	C.Resize(MAXN, MAXN << 1);
	for (int i = 1; i <= n; ++i) cin >> a[i];
	for (int i = 1; i < n; ++i) {
		int u, v; cin >> u >> v;
		C.AddEdgeUndir(u, v);
	}
	Dfs(1, 0);
//	for (int i = 1; i <= n; ++i) cout << dfn[i] << ' '; cout << '\n';
//	for (int i = 1; i <= n; ++i) cout << siz[i] << ' '; cout << '\n';
//	for (int i = 1; i <= n; ++i) cout << w[i] << ' '; cout << '\n';
	T.BuildTree(1, 1, n);
	while (m--) {
		int op; cin >> op;
		if (op == 1) {
			int u, w; cin >> u >> w;
			T.Modify(1, 1, n, dfn[u], w);
		}
		if (op == 2) {
			int u; cin >> u;
			cout << T.Query(1, 1, n, dfn[u], dfn[u] + siz[u] - 1).mx << '\n';
		}
	}
	return 0;
}

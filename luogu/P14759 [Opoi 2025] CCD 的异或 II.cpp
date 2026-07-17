#include <bits/stdc++.h>
using std::cin; using std::cout;
using ll = long long;
template<class T = int>
class ChainForwardStar {
	using weight_type = T;
	using size_type = std::size_t;
	using point_type = unsigned int;
	using edge_type = int;
  public:
	struct Edge { edge_type nx; point_type v; weight_type w; };
	std::vector<edge_type> h;
	std::vector<Edge> e;
	constexpr ChainForwardStar(size_type pt = 0, size_type ed = 0) noexcept : h(pt, -1) { if (ed > 0) e.reserve(ed); }
	void ResizePoint(size_type pt) noexcept { if (pt >= h.size()) h.resize(std::max(pt + 1, h.size() + h.size() / 2), -1); }
	void ResizeEdge(size_type ed) noexcept { if (ed > e.capacity()) e.reserve(ed); }
	void Resize(size_type pt, size_type ed) noexcept { ResizePoint(pt); ResizeEdge(ed); }
	void Clear() noexcept { e.clear(); std::fill(h.begin(), h.end(), -1); }
	void AddEdge(point_type u, point_type v, weight_type w = 1) noexcept { ResizePoint(static_cast<size_type>(std::max(u, v))); e.push_back({h[u], v, w}); h[u] = e.size() - 1; }
	void AddEdgeUndir(point_type u, point_type v, weight_type w = 1) noexcept { AddEdge(u, v, w); AddEdge(v, u, w); }
	template<class Func>
	void ForEach(point_type u, Func func) const noexcept { if (static_cast<size_type>(u) >= h.size()) return; for (edge_type i = h[u]; i != -1; i = e[i].nx) func(e[i].v, e[i].w); }
};
const int MAXN = 1e6 + 5;
int col[MAXN];
int n, m;
ChainForwardStar<> C;
bool Dfs(int u, int c) {
	col[u] = c;
	for (int i = C.h[u]; ~i; i = C.e[i].nx) {
		int v = C.e[i].v;
		if (col[v] == -1) {
			if (!Dfs(v, c ^ 1)) return false;
		}
		else if (col[v] == c) return false;
	}
	return true;
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m;
	C.Resize(n, m << 2);
	for (int i = 1; i <= m; ++i) {
		int l, r; cin >> l >> r;
		C.AddEdgeUndir(l - 1, r);
	}
	ll ans = 1;
	memset(col, -1, sizeof col);
	for (int i = 0; i <= n; ++i) {
		if (col[i] != -1) continue;
		if (!Dfs(i, (i - 1 == 0 ? 0 : col[i - 1]))) {
			cout << 0;
			return 0;
		}
		if (i) ans = (ans << 1) % 998244353;
	}
	cout << ans << '\n';
	for (int i = 1; i <= n; ++i)
		cout << (col[i - 1] ^ col[i]);
	return 0;
}

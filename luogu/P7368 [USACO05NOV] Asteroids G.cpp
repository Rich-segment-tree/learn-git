#include <bits/stdc++.h>
using std::cin; using std::cout;
using ll = long long;
const int MAXN = 505;
int n, k;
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
ChainForwardStar<> C;
int match[MAXN * 2];
bool vis[MAXN * 2];
bool Dfs(int u) {
	for (int i = C.h[u]; ~i; i = C.e[i].nx) {
		int v = C.e[i].v;
		if (vis[v]) continue;
		vis[v] = true;
		if (!match[v] || Dfs(match[v])) {
			match[v] = u;
			return true;
		}
	}
	return false;
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> k;
	C.Resize(n * 2, k * 2);
	for (int i = 1; i <= k; ++i) {
		int x, y; cin >> x >> y;
		C.AddEdge(x, y + n);
	}
	int ans = 0;
	for (int i = 1; i <= n; ++i) {
		memset(vis, 0, sizeof vis);
		if (Dfs(i)) ++ans;
	}
	cout << ans;
	return 0;
}

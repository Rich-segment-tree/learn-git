//[BCSP-X 2024 12 月初中组] 贸易
#include <bits/stdc++.h>
using std::cin; using std::cout;
using ll = long long;
template<typename T = int>
class ChainForwardStar {
	using weight_type = T;
	using size_type = std::size_t;
	using point_type = int;
	using edge_type = int;
  public:
	struct Edge {
		edge_type nx; point_type v; weight_type w;
	};
	std::vector<edge_type> h;
	std::vector<Edge> e;
	constexpr ChainForwardStar(size_type pt = 0, size_type ed = 0) noexcept : h(pt, -1) { if (ed > 0) e.reserve(ed); }
	void ResizePoint(size_type pt) noexcept { if (pt >= h.size()) h.resize(pt + 1, -1); }
	void ResizeEdge(size_type ed) noexcept { if (ed > e.capacity()) e.reserve(ed); }
	void Resize(size_type pt, size_type ed) noexcept { ResizePoint(pt); ResizeEdge(ed); }
	void Clear() noexcept { e.clear(); std::fill(h.begin(), h.end(), -1); }
	void AddEdge(point_type u, point_type v, weight_type w = 1) noexcept { if (u < 0 || v < 0) return; if (u >= static_cast<point_type>(h.size()) || v >= static_cast<point_type>(h.size())) ResizePoint(static_cast<size_type>(std::max(u, v))); e.push_back({h[u], v, w}); h[u] = e.size() - 1; }
	void AddEdgeUndir(point_type u, point_type v, weight_type w = 1) noexcept { AddEdge(u, v, w); AddEdge(v, u, w); }
	template<typename Func>
	void ForEach(point_type u, Func func) const noexcept { for (edge_type i = h[u]; i != -1; i = e[i].nx) func(e[i].v, e[i].w); }
};
ChainForwardStar<ll> C;
const int MAXN = 2e5 + 10, MAXM = 2e5 + 10, MAXK = MAXN;
int n, m, k;

ll dis[MAXN << 2]; bool vis[MAXN << 2];
void Dijkstra() {
	std::priority_queue<std::pair<ll, int> > pq;
	memset(dis, 0x3f, sizeof dis);
	memset(vis, 0, sizeof vis);
	dis[1] = 0; pq.push({0ll, 1});
	while (!pq.empty()) {
		int u = pq.top().second; pq.pop();
		if (vis[u]) continue; vis[u] = true;
		C.ForEach(u, [&](int v, int w) {
			if (dis[v] > dis[u] + w) {
				dis[v] = dis[u] + w;
				if (!vis[v]) pq.push({-dis[v], v});
			}
		});
	}
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m >> k;
	C.ResizePoint(n * 4 + 10);
	C.ResizeEdge(20 * m + 10);
	// 第一层原始，第二层免费，第三层*2，第四层既有免费又有*2
	for (int i = 1; i <= m; ++i) {
		int u, v, w; cin >> u >> v >> w;
		C.AddEdgeUndir(u, v, w);
		C.AddEdgeUndir(n + u, n + v, w);
		C.AddEdgeUndir(2 * n + u, 2 * n + v, w);
		C.AddEdgeUndir(3 * n + u, 3 * n + v, w);

		C.AddEdge(u, n + v, 0);
		C.AddEdge(v, n + u, 0);
		C.AddEdge(u, 2 * n + v, 2 * w);
		C.AddEdge(v, 2 * n + u, 2 * w);
		C.AddEdge(u, 3 * n + v, w);
		C.AddEdge(v, 3 * n + u, w);

		C.AddEdge(n + u, 3 * n + v, 2 * w);
		C.AddEdge(n + v, 3 * n + u, 2 * w);

		C.AddEdge(2 * n + u, 3 * n + v, 0);
		C.AddEdge(2 * n + v, 3 * n + u, 0);
	}
	Dijkstra();
	for (int i = 1; i <= k; ++i) {
		int t; cin >> t;
		cout << dis[3 * n + t] << '\n';
	}
	return 0;
}
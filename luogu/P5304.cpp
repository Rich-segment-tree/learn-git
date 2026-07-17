//[GXOI/GZOI2019] 旅行者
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
ChainForwardStar<ll> origin, C;
const int MAXN = 1e5 + 10, MAXM = 5e5 + 10;
int n, m, k;
int special[MAXN];
void Clear() {
	origin.Clear();
	C.Clear();
}
ll dis[MAXN]; bool vis[MAXN];
void Dijkstra(int s) {
	std::priority_queue<std::pair<ll, int> > pq;
	memset(dis, 0x3f, sizeof dis);
	memset(vis, 0, sizeof vis);
	dis[s] = 0;
	pq.push({0, s});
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
void Solve() {
	cin >> n >> m >> k;
	for (int i = 1; i <= m; ++i) {
		int x, y, z; cin >> x >> y >> z;
		origin.AddEdge(x, y, z);
	}
	for (int i = 1; i <= k; ++i) cin >> special[i];
	int s = n + 1, t = n + 2;
	ll ans = 0x3f3f3f3f3f3f3f3fll;
	for (int i = 0; (1 << i) <= n; ++i) {
		C = origin;
		for (int j = 1; j <= k; ++j) {
			if ((special[j] >> i) & 1) {
				C.AddEdge(s, special[j], 0);
			}
			else {
				C.AddEdge(special[j], t, 0);
			}
		}
		Dijkstra(s);
		ans = std::min(ans, dis[t]);
		C = origin;
		for (int j = 1; j <= k; ++j) {
			if ((special[j] >> i) & 1) {
				C.AddEdge(special[j], t, 0);
			}
			else {
				C.AddEdge(s, special[j], 0);
			}
		}
		Dijkstra(s);
		ans = std::min(ans, dis[t]);
	}
	cout << ans << '\n';
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	int t; cin >> t;
	while (t--) {
		Clear();
		Solve();
	}
	return 0;
}

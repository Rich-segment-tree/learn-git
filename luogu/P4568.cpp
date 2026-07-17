//[JLOI2011] 飞行路线
#include <bits/stdc++.h>
using std::cin; using std::cout;
const int MAXN = 1e4 + 10, MAXM = 5e4 + 10;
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
ChainForwardStar<> C;
int n, m, k, s, t;
int dis[20 * MAXN];
bool vis[20 * MAXN];
void Dijkstra() {
	std::priority_queue<std::pair<int, int> > pq;
	memset(dis, 0x3f, sizeof dis);
	dis[s] = 0;
	pq.push({0, s});
	while (!pq.empty()) {
		int u = pq.top().second; pq.pop();
		if (vis[u]) continue; vis[u] = 1;
		C.ForEach(u, [&](int v, int w) {
			if (dis[v] > dis[u] + w) {
				dis[v] = dis[u] + w;
				pq.push({-dis[v], v});
			}
		});
	}
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m >> k >> s >> t;
	++s, ++t;
	C.Clear();
	C.ResizePoint((k + 1) * MAXN + 10);
	C.ResizeEdge(MAXM * (k + 1) * 4 + 10);
	for (int i = 1; i <= m; ++i) {
		int a, b, c; cin >> a >> b >> c;
		++a, ++b;
		for (int j = 0; j <= k; ++j) {
			C.AddEdgeUndir(j * n + a, j * n + b, c);
			C.AddEdge(j * n + a, (j + 1) * n + b, 0);
			C.AddEdge(j * n + b, (j + 1) * n + a, 0);
		}
	}
	Dijkstra();
	int ans = 0x3f3f3f3f;
	for (int j = 0; j <= k; ++j) ans = std::min(ans, dis[j * n + t]);
	cout << ans;
	return 0;
}
//[USACO12FEB] Relocation S
#include <bits/stdc++.h>
using std::cin; using std::cout;
using ll = long long;
const int MAXN = 1e4 + 10, MAXM = 5e4 + 10, MAXK = 6;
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
ChainForwardStar<int> C;
int n, m, k;
int market[MAXK]; bool ismar[MAXN];
int dis[MAXK][MAXN]; bool vis[MAXN];
void Dijkstra(int s, int diss[]) {
	std::priority_queue<std::pair<int, int> > pq;
	memset(diss, 0x3f, sizeof(int) * MAXN);
	memset(vis, 0, sizeof vis);
	diss[s] = 0;
	pq.push({0, s});
	while (!pq.empty()) {
		int u = pq.top().second; pq.pop();
		if (vis[u]) continue; vis[u] = true;
		C.ForEach(u, [&](int v, int w) {
			if (diss[v] > diss[u] + w) {
				diss[v] = diss[u] + w;
				if (!vis[v]) pq.push({-diss[v], v});
			}
		});
	}
}
int a[MAXK];
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m >> k;
	C.Resize(n + 10, m * 2 + 10);
	for (int i = 1; i <= k; ++i) {
		cin >> market[i];
		ismar[market[i]] = true;
	}
	for (int i = 1; i <= m; ++i) {
		int x, y, z; cin >> x >> y >> z;
		C.AddEdgeUndir(x, y, z);
	}
	for (int i = 1; i <= k; ++i) {
		Dijkstra(market[i], dis[i]);
	}
	int ans = 1e9;
	for (int s = 1; s <= n; ++s) {
		if (ismar[s]) continue;
		for (int i = 1; i <= k; ++i) a[i] = i;
		std::sort(a + 1, a + k + 1);
		do {
			int res = dis[a[1]][s];
			for (int i = 1; i < k; ++i)
				res += dis[a[i]][market[a[i + 1]]];
			res += dis[a[k]][s];
			ans = std::min(ans, res);
		} while (std::next_permutation(a + 1, a + k + 1));
	}
	cout << ans;
	return 0;
}

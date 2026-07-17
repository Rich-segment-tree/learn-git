//[GDCPC 2024] 不等式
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
ChainForwardStar<> C;

const int MAXN = 2e5 + 10;
int n, m;
ll a[MAXN];
int din[MAXN];
std::vector<std::pair<int, int> > v[MAXN];
ll ans;
void Topo() {
	std::queue<int> q;
	for (int i = 1; i <= n; ++i) {
		if (!din[i]) q.push(i), a[i] = 1;
	}
	while (!q.empty()) {
		int u = q.front(); q.pop();
		for (auto &tmp : v[u]) {
			int y = tmp.first, z = tmp.second;
			a[u] = std::max(a[u], a[y] + a[z]);
		}
		C.ForEach(u, [&](int v, int w) {
			if (!--din[v]) q.push(v);
		});
	}
	for (int i = 1; i <= n; ++i) {
		ans += a[i];
		if (!a[i]) {
			ans = -1; return;
		}
	}
	if (ans > 1e9) ans = -1;
}
void Solve() {
	cin >> n >> m;
	C.Resize(MAXN, MAXN << 1);
	for (int i = 1; i <= m; ++i) {
		int x, y, z; cin >> x >> y >> z;
		C.AddEdge(y, x);
		C.AddEdge(z, x);
		din[x] += 2;
		v[x].push_back({y, z});
	}
	Topo();
	cout << ans;
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	Solve();
	return 0;
}

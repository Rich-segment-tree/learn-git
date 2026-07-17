#include <bits/stdc++.h>
#define rep(i, a, b) for (auto i = (a), _end_ = (b); (i <= _end_); ++i)
#define per(i, a, b) for (auto i = (a), _end_ = (b); (i >= _end_); --i)
using std::cin; using std::cout;
using ll = long long;
const int MAXN = 1e5 + 5, MAXM = 5e5 + 5;
int n, m;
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
int dfn[MAXN], low[MAXN], timestamp;
bool cutv[MAXN];
int sz[MAXN];
ll ans[MAXN];
void Tarjan(int u, int fa) {
	dfn[u] = low[u] = ++timestamp;
	sz[u] = 1;
	int son = 0, sum = 0;
	for (int i = C.h[u]; ~i; i = C.e[i].nx) {
		int v = C.e[i].v;
		if (v == fa) continue;
		if (!dfn[v]) {
			++son;
			Tarjan(v, u);
			sz[u] += sz[v];
			low[u] = std::min(low[u], low[v]);
			if (low[v] >= dfn[u]) {
				++son;
				ans[u] += (ll)sz[v] * (n - sz[v]);
				sum += sz[v];
				if (fa != 0) cutv[u] = true;
			}
		}
		else low[u] = std::min(low[u], dfn[v]);
	}
	if (fa == 0 && son >= 2) cutv[u] = true;
	if (!cutv[u]) ans[u] = 2 * (n - 1);
	else ans[u] += ((ll)(n - 1) + (ll)(n - sum - 1) * (sum + 1));
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	C.Resize(MAXN, MAXM << 1);
	cin >> n >> m;
	rep (i, 1, m) {
		int a, b;
		cin >> a >> b;
		C.AddEdgeUndir(a, b);
	}
	for (int i = 1; i <= n; ++i) if (!dfn[i]) Tarjan(i, 0);
	for (int i = 1; i <= n; ++i) cout << ans[i] << '\n';
	return 0;
}

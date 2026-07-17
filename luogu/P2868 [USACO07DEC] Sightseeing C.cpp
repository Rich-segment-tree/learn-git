#include <algorithm>
#include <bits/stdc++.h>
#define rep(i, a, b) for (auto i = (a), _end_ = (b); (i <= _end_); ++i)
#define per(i, a, b) for (auto i = (a), _end_ = (b); (i >= _end_); --i)
using std::cin; using std::cout;
using ll = long long;
const int MAXN = 1e4 + 5, MAXM = 5e4 + 5;
int n, m;
int f[MAXN];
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
ChainForwardStar<double> C;
struct Edge {
	int u, v, w;
} e[MAXM];
double dis[MAXN];
int viscnt[MAXN];
std::queue<int> q;
bool inq[MAXN];
bool Spfa(int s) {
	std::fill(dis + 1, dis + n + 1, 1e10);
	memset(viscnt, 0, sizeof viscnt);
	memset(inq, 0, sizeof inq);
	dis[s] = 0; q.push(s); inq[s] = true;
	while (!q.empty()) {
		int u = q.front(); q.pop();
		inq[u] = 0;
		++viscnt[u];
		if (viscnt[u] >= n + 1) return true;
		for (int i = C.h[u]; ~i; i = C.e[i].nx) {
			int v = C.e[i].v;
			double w = C.e[i].w;
			if (dis[v] > dis[u] + w) {
				dis[v] = dis[u] + w;
				if (!inq[v]) {
					q.push(v); inq[v] = true;
				}
			}
		}
	}
	return false;
}
bool Check(double x) {
	C.Clear();
	rep (i, 1, m) {
		C.AddEdge(e[i].u, e[i].v, x * e[i].w - f[e[i].u]);
	}
	rep (i, 1, n) C.AddEdge(0, i, 0);
	return Spfa(0);
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	C.Resize(MAXN, MAXN + MAXM);
	cin >> n >> m;
	rep (i, 1, n) cin >> f[i];
	rep (i, 1, m) cin >> e[i].u >> e[i].v >> e[i].w;
	double l = 0, r = 1e6 + 10, ans;
	while (r - l > 1e-5) {
		double mid = (l + r) / 2.0;
		if (Check(mid)) {
			l = mid;
			ans = mid;
		}
		else {
			r = mid;
		}
	}
	cout << std::fixed << std::setprecision(2) << ans;
	return 0;
}

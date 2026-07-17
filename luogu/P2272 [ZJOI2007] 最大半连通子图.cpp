//[ZJOI2007] 最大半连通子图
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
const int MAXN = 1e5 + 10, MAXM = 1e6 + 10;
ChainForwardStar<> C(MAXN, MAXM), C1(MAXN, MAXM);
int n, m, x;
int dfn[MAXN], low[MAXN], timestamp;
int scc[MAXN], cnt, sz[MAXN];
std::stack<int> stk; bool instk[MAXN];
void Tarjan(int u) {
	dfn[u] = low[u] = ++timestamp;
	stk.push(u); instk[u] = true;
	C.ForEach(u, [&](int v, int w) {
		if (!dfn[v]) {
			Tarjan(v);
			low[u] = std::min(low[u], low[v]);
		}
		else if (instk[v]) {
			low[u] = std::min(low[u], dfn[v]);
		}
	});
	if (dfn[u] == low[u]) {
		++cnt;
		int x;
		do {
			x = stk.top(); stk.pop();
			instk[x] = false;
			scc[x] = cnt;
			++sz[cnt];
		 } while (x != u);
	}
}
std::set<std::pair<int, int> > s;
int sccdin[MAXN], dp[MAXN], way[MAXN];
ll k, c;
void Topo() {
	std::queue<int> q;
	for (int i = 1; i <= cnt; ++i) {
		if (!sccdin[i]) q.push(i), dp[i] = sz[i], way[i] = 1;
	}
	while (!q.empty()) {
		int u = q.front(); q.pop();
		C1.ForEach(u, [&](int v, int w) {
			if (dp[u] + sz[v] > dp[v]) {
				dp[v] = dp[u] + sz[v];
				way[v] = way[u];
			}
			else if (dp[u] + sz[v] == dp[v]) {
				way[v] += way[u];
				way[v] %= x;
			}
			if (!--sccdin[v]) q.push(v);
		});
	}
	for (int i = 1; i <= cnt; ++i) {
		if (dp[i] > k) k = dp[i], c = way[i];
		else if (dp[i] == k) c += way[i];
		c %= x;
	}
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m >> x;
	for (int i = 1; i <= m; ++i) {
		int a, b; cin >> a >> b;
		C.AddEdge(a, b);
	}
	for (int i = 1; i <= n; ++i) {
		if (!dfn[i]) Tarjan(i);
	}
	for (int u = 1; u <= n; ++u) {
		C.ForEach(u, [&](int v, int w) {
			if (scc[u] == scc[v]) return;
			s.insert({scc[u], scc[v]});
		});
	}
	for (auto tmp : s) {
		int a = tmp.first, b = tmp.second;
		C1.AddEdge(a, b);
		++sccdin[b];
	}
	Topo();
	cout << k << '\n' << c % x;
	return 0;
}

#include <bits/stdc++.h>
#define rep(i, a, b) for (auto i = (a), _end_ = (b); (i <= _end_); ++i)
#define per(i, a, b) for (auto i = (a), _end_ = (b); (i >= _end_); --i)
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
const int MAXN = 1e5 + 5, MAXM = 3e5 + 5, LOGN = 20;
int n, m;
ll sum, ans = 0x3f3f3f3f3f3f3f3fll;
struct Edge {
	int u, v, w;
	bool used;
	bool operator < (const Edge &oth) const {
		return w < oth.w;
	}
} e[MAXM];
struct DSU {
	int fa[MAXN];
	void Init(int n) { rep (i, 0, n) fa[i] = i; }
	int Find(int x) { return x == fa[x] ? x : fa[x] = Find(fa[x]); }
	bool Merge(int x, int y) { 
		x = Find(x), y = Find(y);
		if (x == y) return false;
		fa[y] = x; return true;
	}
} U;
int dep[MAXN], fa[MAXN][20], mx1[MAXN][20], mx2[MAXN][20];
void MergeVal(int a, int b, int &m1, int &m2) {
	// 想新加入的最大（严格）次大和原来的最大次大，保存在 m1 m2 里
	int mx1 = -1, mx2 = -1;
	mx1 = std::max({a, b, m1, m2});
	auto Add = [&](int x) {
		if (x != mx1) mx2 = std::max(mx2, x);
	};
	Add(a); Add(b); Add(m1), Add(m2);
	m1 = mx1, m2 = mx2;
}
void Dfs(int u, int f, int len) {
	dep[u] = dep[f] + 1;
	fa[u][0] = f;
	mx1[u][0] = len;
	mx2[u][0] = -1;
	rep (i, 1, 19) {
		int fa_u_i_1 = fa[u][i - 1];
		fa[u][i] = fa[fa_u_i_1][i - 1];
		MergeVal(mx1[u][i - 1], mx2[u][i - 1], mx1[u][i], mx2[u][i]);
		MergeVal(mx1[fa_u_i_1][i - 1], mx2[fa_u_i_1][i - 1], mx1[u][i], mx2[u][i]);
	}
	for (int i = C.h[u]; ~i; i = C.e[i].nx) {
		int v = C.e[i].v, w = C.e[i].w;
		if (v == f) continue;
		Dfs(v, u, w);
	}
}
void Query(int x, int y, int &m1, int &m2) {
	if (x == y) return;
	if (dep[x] < dep[y]) std::swap(x, y);
	for (int i = 19; i >= 0; --i) {
		if (dep[fa[x][i]] >= dep[y]) {
			MergeVal(mx1[x][i], mx2[x][i], m1, m2);
			x = fa[x][i];
		}
	}
	if (x == y) return;
	for (int i = 19; i >= 0; --i) {
		if (fa[x][i] != fa[y][i]) {
			MergeVal(mx1[x][i], mx2[x][i], m1, m2);
			x = fa[x][i];
			MergeVal(mx1[y][i], mx2[y][i], m1, m2);
			y = fa[y][i];
		}
	}
	MergeVal(mx1[x][0], mx2[x][0], m1, m2);
	MergeVal(mx1[y][0], mx2[y][0], m1, m2);
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	C.Resize(MAXN, MAXM << 1);
	memset(mx1, -1, sizeof mx1);
	memset(mx2, -1, sizeof mx2);
	cin >> n >> m;
	rep (i, 1, m) {
		cin >> e[i].u >> e[i].v >> e[i].w;
		e[i].used = false;
	}
	std::sort(e + 1, e + m + 1);
	U.Init(n);
	rep (i, 1, m) {
		int u = e[i].u, v = e[i].v, w = e[i].w;
		if (U.Merge(u, v)) {
			sum += w;
			e[i].used = true;
			C.AddEdgeUndir(u, v, w);
		}
	}
	Dfs(1, 0, -1);
	rep (i, 1, m) {
		if (e[i].used) continue;
		int u = e[i].u, v = e[i].v, w = e[i].w;
		if (u == v) continue;
		int m1 = -1, m2 = -1;
		Query(u, v, m1, m2);
		if (w == m1 && m2 != -1) {
			ans = std::min(ans, sum - m2 + w);
		}
		else if (w > m1) {
			ans = std::min(ans, sum - m1 + w);
		}
	}
	cout << ans;
	return 0;
}

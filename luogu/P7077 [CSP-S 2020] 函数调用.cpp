//[CSP-S 2020] 函数调用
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
ChainForwardStar<int> C;
const int MAXN = 1e5 + 10, MAXM = MAXN, MAXQ = MAXN;
const unsigned int p = 998244353;
int n, m, q;
ll a[MAXN];
struct Que {
	int op, p;
	ll v, mul; // 函数调用一次会乘上
	ll cnt; // 加法的调用次数
} f[MAXN];
int inde[MAXN], ord[MAXN], cnt;
void Topo() {
	std::queue<int> q;
	for (int i = 1; i <= m; ++i) if (!inde[i]) q.push(i);
	while (!q.empty()) {
		int u = q.front(); q.pop();
		ord[++cnt] = u;
		C.ForEach(u, [&](int v, int w) {
			if (!--inde[v]) q.push(v);
		});
	}
}
void GetMul() {
	for (int i = m; i >= 1; --i) {
		int u = ord[i];
		C.ForEach(u, [&](int v, int w) {
			f[u].mul = f[u].mul * f[v].mul % p;
		});
	}
}
void GetSum() {
	for (int i = 1; i <= m; ++i) {
		int u = ord[i]; ll mul = 1;
		C.ForEach(u, [&](int v, int w) {
			f[v].cnt = (f[v].cnt + f[u].cnt * mul % p) % p;
			mul = mul * f[v].mul % p;
		});
	}
}
int call[MAXQ];
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	C.Resize(MAXN, 1e6 + 10);
	cin >> n;
	for (int i = 1; i <= n; ++i) cin >> a[i];
	cin >> m;
	for (int i = 1; i <= m; ++i) {
		cin >> f[i].op;
		if (f[i].op == 1) {
			cin >> f[i].p >> f[i].v;
			f[i].mul = 1;
		}
		if (f[i].op == 2) {
			cin >> f[i].v;
			f[i].mul = f[i].v;
		}
		if (f[i].op == 3) {
			int c; cin >> c;
			f[i].mul = 1;
			for (int j = 1; j <= c; ++j) {
				int x; cin >> x;
				C.AddEdge(i, x);
				++inde[x];
			}
		}
	}
	Topo();
	GetMul();
	cin >> q; ll totmul = 1;
	for (int i = 1; i <= q; ++i)
		cin >> call[i];
	for (int i = q; i >= 1; --i) {
		int x = call[i];
		f[x].cnt = (f[x].cnt + totmul) % p; // 函数调用次数增多
		totmul = totmul * f[x].mul % p;
	}
	GetSum();
	for (int i = 1; i <= n; ++i)
		a[i] = a[i] * totmul % p;
	for (int i = 1; i <= m; ++i) {
		if (f[i].op == 1)
			a[f[i].p] = (a[f[i].p] + f[i].v * f[i].cnt % p) % p;
	}
	for (int i = 1; i <= n; ++i) cout << a[i] << ' ';
	return 0;
}

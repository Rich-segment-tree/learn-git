//[COCI 2020/2021 #1] Papričice
#include <bits/stdc++.h>
using std::cin;
using std::cout;
using ll = long long;
using ull = unsigned long long;
using uint = unsigned int;
using db = double;
using ldb = long double;
using str = std::string;
using pii = std::pair<int, int>;
using pll = std::pair<ll, ll>;
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(int i = (a); i >= (b); --i)
#define mp make_pair
#define ft first
#define sd second
#define ppb pop_back
#define ppf pop_front
#define pb push_back
#define pf push_front
#define eb emplace_back
#define ef emplace_front
#define clr clear
#define ins insert
#define ers erase
#define Mem(a, b) memset(a, b, sizeof a)
#define Copy(a, b) memcpy(a, b, sizeof b)
#define Debug(x) std::cerr << #x << '=' << x << ' '
#define File(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
#define tplTp template<typename Tp>
#define il inline
#define cil constexpr inline
// #define int ll
// #define double ldb
const int MAXN = 2e5 + 10;
int n;
template<typename Tp>
class ChainForwardStar {
  public:
	struct Edge {
		int v, nx;
		Tp w;
		Edge(int v_, int nx_, Tp w_): v(v_), nx(nx_), w(w_) {}
	};
	std::vector<int> h;
	std::vector<Edge> e;

	ChainForwardStar(int pt = 0, int ed = 0) { h.resize(pt, -1); e.reserve(ed); }
	void ResizePoint(int pt) { if (pt >= h.size()) h.resize(pt + 1, -1); }
	void ResizeEdge(int ed) { e.reserve(ed); }
	void Clear() { e.clear(); std::fill(h.begin(), h.end(), -1); }
	void AddEdge(int u, int v, Tp w = 1) {
		if (u >= h.size()) h.resize(u + 1, -1);
		if (v >= h.size()) h.resize(v + 1, -1);
		e.emplace_back(v, h[u], w); h[u] = e.size() - 1;
	}
	void AddEdgeUndirected(int u, int v, Tp w = 1) {
		AddEdge(u, v, w); AddEdge(v, u, w);
	}
	template<typename Func>
	void ForEach(int u, Func func) const {
		for (int i = h[u]; i != -1; i = e[i].nx)
			func(e[i].v, e[i].w);
	}
};
ChainForwardStar<int> C(MAXN, MAXN << 1);
int sz[MAXN];
std::vector<int> g;
struct Edge {
	int u, v;
} e[MAXN];
int cnt;
int ans = INT_MAX;
void Dfs(int u, int fa) {
	sz[u] += 1;
	for (int i = C.h[u]; i != -1; i = C.e[i].nx) {
		int v = C.e[i].v;
		if (v == fa) continue;
		Dfs(v, u);
		sz[u] += sz[v];
	}
}
void Upd(int a, int b) {
	int c = n - a - b;
	ans = std::min(ans, std::max({a, b, c}) - std::min({a, b, c}));
}
std::multiset<int> ace, oth;
void Solve(int u, int fa) {
	if (!ace.empty()) {
		auto it = ace.lower_bound((n - sz[u]) / 2 + sz[u]);
		if (it != ace.end())
			Upd(sz[u], *it - sz[u]);
		if (it != ace.begin()) {
			--it;
			Upd(sz[u], *it - sz[u]);
		}
	}
	if (!oth.empty()) {
		auto it = oth.lower_bound((n - sz[u]) / 2);
		if (it != oth.end())
			Upd(sz[u], *it);
		if (it != oth.begin()) {
			--it;
			Upd(sz[u], *it);
		}
	}
	if (u != 1) ace.ins(sz[u]);
	for (int i = C.h[u]; i != -1; i = C.e[i].nx) {
		int v = C.e[i].v;
		if (v == fa) continue;
		Solve(v, u);
	}
	if (u != 1) {
		ace.ers(ace.find(sz[u]));
		oth.ins(sz[u]);
	}
}
int main() {
	//File("infected");
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n;
	rep(i, 1, n - 1) {
		int x, y;
		cin >> x >> y;
		C.AddEdgeUndirected(x, y);
	}
	Dfs(1, 0);
	Solve(1, 0);
	cout << ans;
	return 0;
}
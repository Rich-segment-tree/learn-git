//Qtree3
#include <bits/stdc++.h>
using std::cin;
using std::cout;
using std::max;
using std::min;
using std::swap;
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
#define tplTpArgs template<typename Tp, typename Args>
#define il inline
#define cil constexpr inline
tplTpArgs il void Max(Tp &x, Args y) { if (x < y) x = y; }
tplTpArgs il void Min(Tp &x, Args y) { if (x > y) x = y; }
const ll P = 1e9 + 7;
tplTpArgs il void ModAdd(Tp &x, Args y) { x += y; if (x >= P) x -= P; if (x < 0) x += P; }
tplTpArgs il void ModSub(Tp &x, Args y) { x -= y; if (x < 0) x += P; }
tplTpArgs il void ModMul(Tp &x, Args y) { (x *= y) %= P; if (x < 0) x += P; }
// #define int ll
// #define double ldb
tplTp class ChainForwardStar {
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
const int MAXN = 1e5 + 10;
ChainForwardStar<int> C(MAXN, MAXN << 1);
int n, q;
int dep[MAXN], fa[MAXN], sz[MAXN], son[MAXN];
void Dfs1(int u, int f) {
	dep[u] = dep[f] + 1;
	fa[u] = f;
	sz[u] = 1;
	son[u] = 0;
	for (int i = C.h[u]; i != -1; i = C.e[i].nx) {
		int v = C.e[i].v;
		if (v == f) continue;
		Dfs1(v, u);
		sz[u] += sz[v];
		if (sz[v] > sz[son[u]]) son[u] = v;
	}
}
int top[MAXN], id[MAXN], cnt, dfn[MAXN];
void Dfs2(int u, int topf) {
	top[u] = topf;
	id[u] = ++cnt;
	dfn[cnt] = u;
	if (son[u] == 0) return;
	Dfs2(son[u], topf);
	for (int i = C.h[u]; i != -1; i = C.e[i].nx) {
		int v = C.e[i].v;
		if (v == fa[u] || v == son[u]) continue;
		Dfs2(v, v);
	}
}
int co[MAXN];
std::set<int> ans[MAXN];
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> q;
	rep(i, 1, n - 1) {
		int u, v;
		cin >> u >> v;
		C.AddEdgeUndirected(u, v);
	}
	Dfs1(1, 0);
	Dfs2(1, 1);
	while (q--) {
		int opt, x;
		cin >> opt >> x;
		if (opt == 0) {
			co[x] ^= 1;
			if (co[x] == 1) ans[top[x]].ins(id[x]);
			else ans[top[x]].ers(id[x]);
		}
		else {
			int res = 0x3f3f3f3f;
			while (x) {
				if (!ans[top[x]].empty()) {
					int k = *ans[top[x]].begin();
					if (dep[dfn[k]] <= dep[x]) res = dfn[k];
				}
				x = fa[top[x]];
			}
			cout << (res == 0x3f3f3f3f ? -1 : res) << '\n';
		}
	}
	return 0;
}
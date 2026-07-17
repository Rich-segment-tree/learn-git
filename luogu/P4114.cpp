//Qtree1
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
int n;
struct Edge {
	int u, v;
} e[MAXN];
int dep[MAXN], fa[MAXN], sz[MAXN], son[MAXN];
void Dfs1(int u, int f) {
	dep[u] = dep[f] + 1;
	fa[u] = f;
	sz[u] = 1;
	for (int i = C.h[u]; i != -1; i = C.e[i].nx) {
		int v = C.e[i].v;
		if (v == f) continue;
		Dfs1(v, u);
		sz[u] += sz[v];
		if (sz[v] > sz[son[u]]) son[u] = v;
	}
}
int top[MAXN], cnt, id[MAXN];
int w[MAXN]; // 一个点的权值指的是它和它父亲那条边的权值
void Dfs2(int u, int topf, int wei) {
	top[u] = topf;
	id[u] = ++cnt;
	::w[cnt] = wei;
	if (son[u] == 0) return;
	for (int i = C.h[u]; i != -1; i = C.e[i].nx) {
		int v = C.e[i].v;
		if (v != son[u]) continue;
		Dfs2(v, topf, C.e[i].w);
	}
	for (int i = C.h[u]; i != -1; i = C.e[i].nx) {
		int v = C.e[i].v;
		if (v == son[u] || v == fa[u]) continue;
		Dfs2(v, v, C.e[i].w);
	}
}
class SegmentTree {
#define mid ((l + r) >> 1)
#define ls (p << 1)
#define rs (p << 1 | 1)
#define lson ls, l, mid
#define rson rs, mid + 1, r
	struct Node {
		int val;
		Node operator + (const Node &oth) {
			Node res;
			res.val = std::max(val, oth.val);
			return res;
		}
	} t[MAXN << 2];
  public:
	void BuildTree(int p, int l, int r, int *a) {
		if (l == r) {
			t[p].val = a[l];
			return;
		}
		BuildTree(lson, a);
		BuildTree(rson, a);
		t[p] = t[ls] + t[rs];
	}
	void Modify(int p, int l, int r, int x, int v) {
		if (l == r) {
			t[p].val = v;
			return;
		}
		if (x <= mid) Modify(lson, x, v);
		else Modify(rson, x, v);
		t[p] = t[ls] + t[rs];
	}
	int Query(int p, int l, int r, int x, int y) {
		if (x <= l && r <= y) return t[p].val;
		int res = INT_MIN;
		if (x <= mid) Max(res, Query(lson, x, y));
		if (y > mid) Max(res, Query(rson, x, y));
		return res;
	}
#undef mid
#undef ls
#undef rs
#undef lson
#undef rson
} T;
void Change(int i, int t) {
	int u = e[i].u, f = e[i].v;
	if (fa[f] == u) swap(u, f);
	T.Modify(1, 1, n, id[u], t);
}
int Query(int x, int y) {
	if (x == y) return 0;
	int res = INT_MIN;
	while (top[x] != top[y]) {
		if (dep[top[x]] < dep[top[y]]) swap(x, y);
		Max(res, T.Query(1, 1, n, id[top[x]], id[x]));
		x = fa[top[x]];
	}
	if (dep[x] > dep[y]) swap(x, y);
	Max(res, T.Query(1, 1, n, id[x] + 1, id[y]));
	return res;
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n;
	rep(i, 1, n - 1) {
		int u, v, w;
		cin >> u >> v >> w;
		e[i].u = u, e[i].v = v;
		C.AddEdgeUndirected(u, v, w);
	}
	Dfs1(1, 0);
	Dfs2(1, 1, 0);
	T.BuildTree(1, 1, n, w);
	char ch[10];
	while (true) {
		cin >> ch;
		int a, b;
		if (ch[0] == 'C') {
			cin >> a >> b;
			Change(a, b);
		}
		else if (ch[0] == 'Q') {
			cin >> a >> b;
			cout << Query(a, b) << '\n';
		}
		else if (ch[0] == 'D') break;
	}
	return 0;
}
//【模板】重链剖分/树链剖分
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
ll p;
tplTpArgs il void ModAdd(Tp &x, Args y) { x += y; if (x >= p) x -= p; if (x < 0) x += p; }
tplTpArgs il void ModSub(Tp &x, Args y) { x -= y; if (x < 0) x += p; }
tplTpArgs il void ModMul(Tp &x, Args y) { (x *= y) %= p; if (x < 0) x += p; }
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
};
const int MAXN = 1e5 + 10;
int n, m, rt;
int w1[MAXN];
ChainForwardStar<int> C(MAXN, MAXN << 1);
int dep[MAXN], fa[MAXN], sz[MAXN];
int son[MAXN]; // 重儿子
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
int top[MAXN]; // 所在链的链头
int id[MAXN]; // 新编号
int cnt; // 计数器
ll w[MAXN]; // 新权值
void Dfs2(int u, int topf) {
	id[u] = ++cnt;
	w[cnt] = w1[u] % p;
	top[u] = topf;
	if (son[u] == 0) return;
	Dfs2(son[u], topf); // 先去重儿子，再去轻儿子
	// 所以每一条重链上的编号就是连续的
	// 因为是 Dfs，所以每一棵子树上的编号也是连续的
	// 所以线段树上求一棵子树的和就访问节点 id[u] ~ id[u] + sz[u] - 1
	for (int i = C.h[u]; i != -1; i = C.e[i].nx) {
		int v = C.e[i].v;
		if (v == son[u] || v == fa[u]) continue;
		Dfs2(v, v); // 轻链以 v 开头
	}
}
tplTp class SegmentTree {
#define mid ((l + r) >> 1)
#define ls (p << 1)
#define rs (p << 1 | 1)
#define lson ls, l, mid
#define rson rs, mid + 1, r
	struct Node {
		Tp sum, addtag;
		Node(): sum(0), addtag(0) {}
		Node operator + (const Node &oth) {
			Node res;
			res.sum = (this->sum + oth.sum) % p;
			res.addtag = 0;
			return res;
		}
	} t[MAXN << 2];
	void Add(int p, int l, int r, Tp v) {
		ModAdd(t[p].sum, (r - l + 1) * v % ::p);
		ModAdd(t[p].addtag, v);
	}
	void PushDown(int p, int l, int r) {
		if (t[p].addtag != 0) {
			Add(lson, t[p].addtag);
			Add(rson, t[p].addtag);
			t[p].addtag = 0;
		}
	}
  public:
	void BuildTree(int p, int l, int r, Tp *a) {
		if (l == r) {
			t[p].sum = a[l];
			return;
		}
		BuildTree(lson, a);
		BuildTree(rson, a);
		t[p] = t[ls] + t[rs];
	}
	void Modify(int p, int l, int r, int x, int y, Tp v) {
		if (x <= l && r <= y) {
			Add(p, l, r, v);
			return;
		}
		PushDown(p, l, r);
		if (x <= mid) Modify(lson, x, y, v);
		if (y > mid) Modify(rson, x, y, v);
		t[p] = t[ls] + t[rs];
	}
	Tp Query(int p, int l, int r, int x, int y) {
		if (x <= l && r <= y) return t[p].sum;
		PushDown(p, l, r);
		Tp res = 0;
		if (x <= mid) ModAdd(res, Query(lson, x, y));
		if (y > mid) ModAdd(res, Query(rson, x, y));
		return res;
	}
#undef mid
#undef ls
#undef rs
#undef lson
#undef rson
};
SegmentTree<ll> T;
void ModifyPath(int x, int y, ll v) {
	v %= p;
	while (top[x] != top[y]) { // 不在同一条重链上时
		if (dep[top[x]] < dep[top[y]]) swap(x, y); // 让链头更深的去跳
		T.Modify(1, 1, n, id[top[x]], id[x], v); // 从链头到此处都修改
		x = fa[top[x]]; // 链头已经修改过了，去它的父亲
	}
	if (dep[x] > dep[y]) swap(x, y); // 注意顺序
	T.Modify(1, 1, n, id[x], id[y], v);
}
void ModifyTree(int x, ll v) {
	T.Modify(1, 1, n, id[x], id[x] + sz[x] - 1, v % p);
}
ll QueryPath(int x, int y) {
	ll res = 0;
	while (top[x] != top[y]) {
		if (dep[top[x]] < dep[top[y]]) swap(x, y);
		ModAdd(res, T.Query(1, 1, n, id[top[x]], id[x]));
		x = fa[top[x]];
	}
	if (dep[x] > dep[y]) swap(x, y);
	ModAdd(res, T.Query(1, 1, n, id[x], id[y]));
	return res;
}
ll QueryTree(int x) {
	return T.Query(1, 1, n, id[x], id[x] + sz[x] - 1);
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m >> rt >> p;
	rep(i, 1, n) cin >> w1[i];
	rep(i, 1, n - 1) {
		int x, y;
		cin >> x >> y;
		C.AddEdgeUndirected(x, y);
	}
	Dfs1(rt, 0);
	Dfs2(rt, rt);
	T.BuildTree(1, 1, n, w);
	while (m--) {
		int opt, x, y;
		ll v;
		cin >> opt >> x;
		switch (opt) {
			case 1:
				cin >> y >> v;
				ModifyPath(x, y, v);
				break;
			case 2:
				cin >> y;
				cout << QueryPath(x, y) << '\n';
				break;
			case 3:
				cin >> v;
				ModifyTree(x, v);
				break;
			case 4:
				cout << QueryTree(x) << '\n';
				break;
			default: return 0;
		}
	}
	return 0;
}
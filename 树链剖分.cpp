#include "headers/basic.h"
// #define int ll
/*
重儿子：对于每一个非叶子节点，它的儿子中 儿子数量最多的那一个儿子 为该节点的重儿子
轻儿子：对于每一个非叶子节点，它的儿子中 非重儿子 的剩下所有儿子为轻儿子
叶子节点没有重儿子也没有轻儿子（因为它没有儿子。。）
重边：连接任意两个重儿子的边叫做重边
轻边：剩下的即为轻边
重链：相邻重边连起来的 连接一条重儿子 的链叫重链
对于叶子节点，若其为轻儿子，则有一条以自己为起点的长度为1的链
每一条重链以轻儿子为起点
*/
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
int dfn[MAXN]; // 新编号
int id[MAXN]; // 新编号对应的原来的点
int cnt; // 计数器
ll w[MAXN]; // 新权值
void Dfs2(int u, int topf) {
	dfn[u] = ++cnt;
	id[cnt] = u;
	w[cnt] = w1[u];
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
int Lca(int x, int y) {
	while (top[x] != top[y]) {
		if (dep[top[x]] < dep[top[y]]) swap(x, y);
		x = top[fa[x]];
	}
	return dep[x] > dep[y] ? y : x;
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
			res.sum = this->sum + oth.sum;
			res.addtag = 0;
			return res;
		}
	} t[MAXN << 2];
	void Add(int p, int l, int r, Tp v) {
		t[p].sum += (r - l + 1) * v;
		t[p].addtag += v;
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
		if (x <= mid) res += Query(lson, x, y);
		if (y > mid) res += Query(rson, x, y);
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
	while (top[x] != top[y]) { // 不在同一条重链上时
		if (dep[top[x]] < dep[top[y]]) swap(x, y); // 让链头更深的去跳
		T.Modify(1, 1, n, dfn[top[x]], dfn[x], v); // 从链头到此处都修改
		x = fa[top[x]]; // 链头已经修改过了，去它的父亲
	}
	if (dep[x] > dep[y]) swap(x, y); // 注意顺序
	T.Modify(1, 1, n, dfn[x], dfn[y], v);
}
void ModifyTree(int x, ll v) {
	T.Modify(1, 1, n, dfn[x], dfn[x] + sz[x] - 1, v);
}
ll QueryPath(int x, int y) {
	ll res = 0;
	while (top[x] != top[y]) {
		if (dep[top[x]] < dep[top[y]]) swap(x, y);
		ModAdd(res, T.Query(1, 1, n, dfn[top[x]], dfn[x]));
		x = fa[top[x]];
	}
	if (dep[x] > dep[y]) swap(x, y);
	ModAdd(res, T.Query(1, 1, n, dfn[x], dfn[y]));
	return res;
}
ll QueryTree(int x) {
	return T.Query(1, 1, n, dfn[x], dfn[x] + sz[x] - 1);
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m >> rt;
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

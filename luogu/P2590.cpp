//[ZJOI2008] Ê÷µÄÍ³¼Æ
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using uint = unsigned int;
using db = double;
using ldb = long double;
using str = std::string;
using lll = __int128;
using pii = std::pair<int, int>;
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(int i = (a); i >= (b); --i)
#define il inline
#define mp make_pair
#define popb pop_back
#define popf pop_front
#define pushb push_back
#define pushf push_front
#define ft first
#define sd second
#define mem(a, b) memset(a, b, sizeof a)
#define debug(x) cerr << #x << '=' << x << ' '
#define FILE(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
//#define int ll
const int N = 1e5 + 10, INF = INT_MAX;
int n, q, root, mod;
int wtmp[N], w[N];
template<typename T, const int N, const int M, const int flag>
class chain_forward_star {
  public:
	struct edge {
		int v, nxt;
		T w;
	} e[M * flag];
	int head[N], idx;
	chain_forward_star() {
		clear();
	}
	il void clear() {
		mem(head, -1), idx = 0;
	}
	il void add_edge(const int u, const int v, const T w = 1) {
		e[++idx] = {v, head[u], w};
		head[u] = idx;
	}
};
chain_forward_star<int, N, N, 2> c;
int depth[N];
int fa[N];
int siz[N];
int son[N];
il void dfs1(int u, int f, int deep) {
	depth[u] = deep;
	fa[u] = f;
	siz[u] = 1;
	int maxson = -1;
	for (int i = c.head[u]; i != -1; i = c.e[i].nxt) {
		int v = c.e[i].v;
		if (v == f) continue;
		dfs1(v, u, deep + 1);
		siz[u] += siz[v];
		if (maxson < siz[v]) {
			maxson = siz[v];
			son[u] = v;
		}
	}
}
int id[N];
int top[N];
int cnt;
il void dfs2(int u, int topf) {
	id[u] = ++cnt;
	w[cnt] = wtmp[u];
	top[u] = topf;
	if (son[u] == 0) return;
	dfs2(son[u], topf);
	for (int i = c.head[u]; i != -1; i = c.e[i].nxt) {
		int v = c.e[i].v;
		if (v == fa[u] || v == son[u]) continue;
		dfs2(v, v);
	}
}
template<typename T, const int N>
class segment_tree {
  private:
#define mid ((l + r) >> 1)
#define ls (p << 1)
#define rs (p << 1 | 1)
	struct node {
		T sum, max;
		il node operator + (const node &b) const {
			node res;
			res.sum = sum + b.sum;
			res.max = std::max(max, b.max);
			return res;
		}
	} t[N << 2];
  public:
	il void build_tree(const int p, const int l, const int r, const T *a) {
		if (l == r) {
			t[p].sum = a[l];
			t[p].max = a[l];
			return;
		}
		build_tree(ls, l, mid, a);
		build_tree(rs, mid + 1, r, a);
		t[p] = t[ls] + t[rs];
	}
	il void modify_cov(const int p, const int l, const int r, const int x, const T v) {
		if (l == r) {
			t[p].sum = v;
			t[p].max = v;
			return;
		}
		if (x <= mid) modify_cov(ls, l, mid, x, v);
		else modify_cov(rs, mid + 1, r, x, v);
		t[p] = t[ls] + t[rs];
	}
	node query(const int p, const int l, const int r, const int x, const int y) {
		if (x <= l && r <= y) return t[p];
		if (y <= mid) return query(ls, l, mid, x, y);
		if (x > mid) return query(rs, mid + 1, r, x, y);
		return query(ls, l, mid, x, y) + query(rs, mid + 1, r, x, y);
	}
#undef mid
#undef ls
#undef rs
};
segment_tree<int, N> T;
il int query_sum(int u, int v) {
	int res = 0;
	while (top[u] != top[v]) {
		if (depth[top[u]] < depth[top[v]]) swap(u, v);
		res += T.query(1, 1, n, id[top[u]], id[u]).sum;
		u = fa[top[u]];
	}
	if (depth[u] > depth[v]) swap(u, v);
	res += T.query(1, 1, n, id[u], id[v]).sum;
	return res;
}
il int query_max(int u, int v) {
	int res = -INF;
	while (top[u] != top[v]) {
		if (depth[top[u]] < depth[top[v]]) swap(u, v);
		res = std::max(res, T.query(1, 1, n, id[top[u]], id[u]).max);
		u = fa[top[u]];
	}
	if (depth[u] > depth[v]) swap(u, v);
	res = std::max(res, T.query(1, 1, n, id[u], id[v]).max);
	return res;
}
signed main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0), std::cout.tie(0);
	cin >> n;
	rep(i, 1, n - 1) {
		int x, y;
		cin >> x >> y;
		c.add_edge(x, y);
		c.add_edge(y, x);
	}
	rep(i, 1, n) cin >> wtmp[i];
	dfs1(1, 0, 1);
	dfs2(1, 1);
	T.build_tree(1, 1, n, w);
	cin >> q;
	while (q--) {
		char s[10];
		int a, b;
		cin >> s >> a >> b;
		if (s[1] == 'H') T.modify_cov(1, 1, n, id[a], b);
		if (s[1] == 'M') cout << query_max(a, b) << '\n';
		if (s[1] == 'S') cout << query_sum(a, b) << '\n';
	}
	return 0;
}

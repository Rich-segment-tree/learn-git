//[NOIP2013 提高组] 货车运输
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(int i = (a); i >= (b); --i)
#define il inline
#define mem(a, b) memset(a, b, sizeof a)
#define debug(x) cerr << #x << '=' << x << ' '
const int N = 1e4 + 10, M = 5e4 + 10, INF = INT_MAX;
int n, m, q;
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
	il void add_edge(const int u, const int v, const T w = 1) {//加边
		e[++idx] = {v, head[u], w};
		head[u] = idx;
	}
};
template<const int N>
class union_find {
  public:
	int fa[N];
	union_find() {
		clear();
	}
	il void clear(const int n_ = N - 1) {
		rep(i, 0, n_) fa[i] = i;
	}
	il int find(const int x) {
		return x == fa[x] ? x : fa[x] = find(fa[x]);
	}
	il bool query(const int x, const int y) {
		return find(x) == find(y);
	}
};
chain_forward_star<int, N, M, 2> c;
struct edge {
	int u, v, w;
	il bool operator < (const edge &x) const {
		return x.w < w;
	}
} e[M];
union_find<N> U;
il void kruskal() {
	sort(e + 1, e + m + 1);
	rep(i, 1, m) {
		int u = e[i].u, v = e[i].v, w = e[i].w;
		if (!U.query(u, v)) {
			U.fa[U.find(u)] = U.fa[U.find(v)];
			c.add_edge(u, v, w);
			c.add_edge(v, u, w);
		}
	}
}
int depth[N];
int dis[N][22];
int fa[N][22];
bool vis[N];
void dfs(int now) {
	vis[now] = true;
	for (int i = c.head[now]; i != -1; i = c.e[i].nxt) {
		int v = c.e[i].v;
		if (vis[v]) continue;
		depth[v] = depth[now] + 1;
		fa[v][0] = now;
		dis[v][0] = c.e[i].w;
		dfs(v);
	}
}
int lca(int x, int y) {
	if (!U.query(x, y)) return -1;
	if (depth[x] < depth[y]) swap(x, y);
	int res = INF;
	for (int s = 21; s >= 0; --s)
		if (depth[fa[x][s]] >= depth[y])
			res = min(res, dis[x][s]), x = fa[x][s];
	if (x == y) return res;
	for (int s = 21; s >= 0; --s)
		if (fa[x][s] != fa[y][s])
			res = min({res, dis[x][s], dis[y][s]}), x = fa[x][s], y = fa[y][s];
	return min({res, dis[x][0], dis[y][0]});
}
int main() {
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	cin >> n >> m;
	rep(i, 1, m)
	cin >> e[i].u >> e[i].v >> e[i].w;
	kruskal();
	rep(i, 1, n) {
		if (!vis[i]) {
			depth[i] = 1;
			dfs(i);
			fa[i][0] = i;
			dis[i][0] = INF;
		}
	}
	rep(i, 1, 20) rep(j, 1, n)
	fa[j][i] = fa[fa[j][i - 1]][i - 1],
	           dis[j][i] = min(dis[j][i - 1], dis[fa[j][i - 1]][i - 1]);
	cin >> q;
	while (q--) {
		int x, y;
		cin >> x >> y;
		cout << lca(x, y) << '\n';
	}
	return 0;
}

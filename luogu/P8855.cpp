//[POI2002] ÉÌÎñÂÃÐÐ
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(int i = (a); i >= (b); --i)
#define il inline
#define mem(a, b) memset(a, b, sizeof a)
#define debug(x) cerr << #x << '=' << x << ' '
#define FILE(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
#define int ll
const int N = 30010;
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
int n, m;
int ask[N];
int depth[N];
int dis[N];
int Log2[N];
int fa[N][22];
int ans;
void dfs(int now, int f, int len) {
	depth[now] = depth[f] + 1;
	fa[now][0] = f;
	dis[now] = dis[f] + len;
	rep(i, 1, 21)
	fa[now][i] = fa[fa[now][i - 1]][i - 1];
	for (int i = c.head[now]; i != -1; i = c.e[i].nxt) {
		int v = c.e[i].v, w = c.e[i].w;
		if (v == f) continue;
		dfs(v, now, w);
	}
}
int lca(int x, int y) {
	if (x == y) return x;
	if (depth[x] < depth[y]) swap(x, y);
	for (int s = Log2[depth[x] - depth[y]]; s >= 0; --s)
		if (depth[fa[x][s]] >= depth[y])
			x = fa[x][s];
	if (x == y) return x;
	for (int s = Log2[depth[x]]; s >= 0; --s)
		if (fa[x][s] != fa[y][s])
			x = fa[x][s], y = fa[y][s];
	return fa[x][0];
}
int query(int x, int y) {
	return dis[x] + dis[y] - (dis[lca(x, y)] << 1);
}
signed main() {
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	cin >> n;
	rep(i, 2, n) {
		int a, b;
		cin >> a >> b;
		c.add_edge(a, b);
		c.add_edge(b, a);
	}
	Log2[0] = Log2[1] = 0;
	rep(i, 2, N - 1) Log2[i] = Log2[i >> 1] + 1;
	dfs(1, 0, 0);
	cin >> m;
	rep(i, 1, m) cin >> ask[i];
	rep(i, 1, m - 1)
	ans += query(ask[i], ask[i + 1]);
	cout << ans;
	return 0;
}

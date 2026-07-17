//
#pragma optimize(3, "inline")
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(int i = (a); i >= (b); --i)
#define il inline
#define mem(a,b) memset(a, b, sizeof(a))
#define debug(x) cerr << #x << '=' << x << ' '
#define int ll
//#define double ldb
const int N = 2e5 + 10, M = N;
int n, m;
int dp[N];
template<typename T> class chain_forward_star {//链式前向星
  public:
	struct edge {
		int v, nxt;//终点, 下一条边的编号
		T w;//权值
	} e[M << 1];
	int head[N], idx;
	chain_forward_star() {
		clear();
	}
	void clear() {
		idx = 0;
		memset(head, -1, sizeof head);
	}
	void add_edge(const int u, const int v, const T w = 1) {//加边
		e[++idx] = {v, head[u], w};
		head[u] = idx;
	}
};
chain_forward_star<int> c;
int depth[N];//深度
int fa[N][20];//fa[i][j]为i的第(2^j)父亲
void dfs(int now) {//当前, 父亲
	depth[now] = depth[fa[now][0]] + 1;
	for (int i = 1; i <= 19; ++i)
		fa[now][i] = fa[fa[now][i - 1]][i - 1];
	for (int i = c.head[now]; i != -1; i = c.e[i].nxt) {
		int v = c.e[i].v;
		if (v == fa[now][0]) continue;
		fa[v][0] = now;
		dfs(v);
	}
}
int lca(int x, int y) {//最近公共祖先
	if (x == y) return x;
	if (depth[x] < depth[y]) swap(x, y);
	for (int s = 19; s >= 0; --s) //跳到同一层
		if (depth[fa[x][s]] >= depth[y])
			x = fa[x][s];
	if (x == y) return x;
	for (int s = 19; s >= 0; --s) //一起向上跳
		if (fa[x][s] != fa[y][s])
			x = fa[x][s], y = fa[y][s];
	return fa[x][0];
}
void dfs1(int u, int f) {
	for (int i = c.head[u]; i != -1; i = c.e[i].nxt) {
		int v = c.e[i].v;
		if (v == f) continue;
		dfs1(v, u);
		dp[u] += dp[v];
	}
}
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> n >> m;
	rep(i, 1, n - 1) {
		int x, y;
		cin >> x >> y;
		c.add_edge(x, y);
		c.add_edge(y, x);
	}
	dfs(1);
	rep(i, 1, m) {
		int x, y;
		cin >> x >> y;
		++dp[x], ++dp[y];
		dp[lca(x, y)] -= 2;
	}
	dfs1(1, 0);
	int ans = 0;
	rep(i, 2, n) {
		if (dp[i] == 0)
			ans += m;
		else if (dp[i] == 1)
			++ans;
	}
	cout << ans;
	return 0;
}

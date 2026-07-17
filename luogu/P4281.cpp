//	[AHOI2008] 紧急集合 / 聚会
//#pragma GCC optimize("Ofast")
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef unsigned int uint;
typedef string str;
#define mem(a,b) memset(a,b,sizeof(a))
#define debug(x) cerr<<#x<<'='<<x<<' '
const int N = 500010, M = N, INF = 0x3f3f3f3f;
int n, m;
struct Chain_Forward_Star { //链式前向星
	struct edge {
		int v, w, nxt;//终点,权值,下一条边的编号
	} e[M << 1];//边
	int head[N], idx;
	Chain_Forward_Star() {
		clear();
	}
	void clear() {
		memset(head, -1, sizeof(head));
		idx = 0;
	}
	void add_edge(int u, int v, int w = 1) { //加边
		e[++idx] = edge{v, w, head[u]};
		head[u] = idx;
	}
} C;
struct Least_Common_Ancestors { //最近公共祖先
	int depth[N];//深度
	int dis[N];//到根节点的距离
	int Log2[N];
	int fa[N][32];//fa[i][j]为i的(2^j)的父亲
	Least_Common_Ancestors(int n_ = N - 1) {
		Log2[0] = 0;
		for (int i = 0; i <= n_; ++i)
			Log2[i] = Log2[i >> 1] + 1;
	}
	void dfs(int now, int f, int len) { //当前,父亲,边的长度
		depth[now] = depth[f] + 1;
		fa[now][0] = f;
		dis[now] = dis[f] + len;
		for (int i = 1; i <= 31; ++i)
			fa[now][i] = fa[fa[now][i - 1]][i - 1];
		for (int i = C.head[now]; ~i; i = C.e[i].nxt) {
			int v = C.e[i].v, w = C.e[i].w;
			if (v == f) continue;
			dfs(v, now, w);
		}
	}
	int lca(int x, int y) { //最近公共祖先
		if (x == y) return x;
		if (depth[x] < depth[y]) swap(x, y);
		int s = Log2[depth[x] - depth[y]];
		while (s >= 0) {
			if (depth[fa[x][s]] >= depth[y]) x = fa[x][s];
			--s;
		}
		if (x == y) return x;
		s = Log2[depth[x]];
		while (s >= 0) {
			if (fa[x][s] != fa[y][s])
				x = fa[x][s],
				y = fa[y][s];
			--s;
		}
		return fa[x][0];
	}
	int query(int x, int y) {
		int Lca = lca(x, y);
		return dis[x] + dis[y] - (dis[Lca] << 1);
	}
} L;
int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin >> n >> m;
	for (int i = 1, u, v; i < n; i++) {
		cin >> u >> v;
		C.add_edge(u, v);
		C.add_edge(v, u);
	}
	L.dfs(1, 0, 0);
	while (m--) {
		int x, y, z;
		cin >> x >> y >> z;
		int lca[5] = {0, L.lca(x, y), L.lca(x, z), L.lca(y, z), L.lca(x, L.lca(y, z))};
		int ans = INF;
		for (int i = 1; i <= 4; i++) {
			int tmp = L.query(x, lca[i]) + L.query(y, lca[i]) + L.query(z, lca[i]);
			if (tmp < ans) {
				lca[0] = lca[i];
				ans = tmp;
			}
		}
		cout << lca[0] << ' ' << ans << '\n';
	}
	return 0;
}

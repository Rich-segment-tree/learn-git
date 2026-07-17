#include "headers/basic.h"
const int N = 10, M = 10;
ChainForwardStar<int> C;
int dep[N];
int dis[N];
int fa[N][21];
bool vis[N];
void Dfs(int u, int f, int len) {
	vis[u] = true;
	dep[u] = dep[f] + 1;
	fa[u][0] = f;
	dis[u] = dis[f] + len;
	rep(i, 1, 20) fa[u][i] = fa[fa[u][i - 1]][i - 1];
	for (int i = C.h[u]; i != -1; i = C.e[i].nx) {
		int v = C.e[i].v, w = C.e[i].w;
		if (v == f) continue;
		if (!vis[v])
			Dfs(v, u, w);
	}
}
int Lca(int x, int y) {
	if (x == y) return x;
	if (dep[x] < dep[y]) swap(x, y);
	pre(s, 20, 0)
	if (dep[fa[x][s]] >= dep[y])
		x = fa[x][s];
	if (x == y) return x;
	pre(s, 20, 0)
	if (fa[x][s] != fa[y][s])
		x = fa[x][s], y = fa[y][s];
	return fa[x][0];
}
int Query(int x, int y) {
	return dis[x] + dis[y] - (dis[Lca(x, y)] << 1);
}

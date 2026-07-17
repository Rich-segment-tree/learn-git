//[USACO10MAR] Great Cow Gathering G
#include "headers/basic.h"
const int MAXN = 1e5 + 10;
ChainForwardStar < int, MAXN, MAXN << 1 > C;
int m, c[MAXN];
int size[MAXN]; // 子树上有多少牛
ll dp1[MAXN], dp2[MAXN], ans = LLONG_MAX;
void Dfs1(int u, int f) {
	size[u] += c[u];
	for (int i = C.h[u]; i != -1; i = C.e[i].nx) {
		int v = C.e[i].v, w = C.e[i].w;
		if (v == f) continue;
		Dfs1(v, u);
		size[u] += size[v];
		dp1[u] += dp1[v] + 1ll * size[v] * w;
	}
}
void Dfs2(int u, int f) {
	for (int i = C.h[u]; i != -1; i = C.e[i].nx) {
		int v = C.e[i].v, w = C.e[i].w;
		if (v == f) continue;
		dp2[v] = dp1[u] - (dp1[v] + 1ll * size[v] * w) + dp2[u] + 1ll * (size[1] - size[v]) * w;
		// u 除了 v 子树外移动到 u 的代价	 所有牛从 u 移动到 v ，除了在 v 子树上的节点
		Dfs2(v, u);
	}
}
int main() {
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	cin >> m;
	rep(i, 1, m) cin >> c[i];
	rep(i, 1, m - 1) {
		int a, b, c;
		cin >> a >> b >> c;
		C.AddEdge(a, b, c);
		C.AddEdge(b, a, c);
	}
	Dfs1(1, 0);
	Dfs2(1, 0);
	rep(i, 1, m)
	ans = min(ans, dp1[i] + dp2[i]);
	cout << ans;
	return 0;
}
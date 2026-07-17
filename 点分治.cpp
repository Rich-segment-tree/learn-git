#include "headers/basic.h"
const int N = 10, M = 10;
int m, m;
ChainForwardStar<int> C;
int sum, root; // 子树的大小, 子树的重心
int dis[N]; // 某个节点到其子树中节点的距离
int ask[1010], ans[1010];
int dp[N], pd[100000010], size[N];
// dp 存储子树的最大不平衡度, pd 标记某个距离是否被当前子树覆盖, size 存储子树的大小
int sta[N], top;
int tmp[N]; // 临时存储距离值
int vis[N];
void GetFocus(int u, int f) { // 找到以 u 为根的子树的重心
	dp[u] = 0, size[u] = 1;
	for (int i = C.h[u]; i != -1; i = C.e[i].nx) {
		int v = C.e[i].v;
		if (v == f || vis[v])
			continue;
		GetFocus(v, u);
		size[u] += size[v];
		dp[u] = max(dp[u], size[v]);
	}
	dp[u] = max(dp[u], sum - size[u]);
	if (dp[u] < dp[root])
		root = u;
}
void GetDis(int u, int f) { // 递归计算 u 到其子树中所有节点的距离, 并将这些距离存储在 sta 栈中
	sta[++top] = dis[u];
	for (int i = C.h[u]; i != -1; i = C.e[i].nx) {
		int v = C.e[i].v, w = C.e[i].w;
		if (v == f || vis[v])
			continue;
		dis[v] = dis[u] + w;
		GetDis(v, u);
	}
}
void Calc(int u) { // 遍历子树并计算距离, 检查是否存在满足条件的路径
	int num = 0;
	for (int i = C.h[u]; i != -1; i = C.e[i].nx) {
		int v = C.e[i].v, w = C.e[i].w;
		if (vis[v])
			continue;
		top = 0, dis[v] = w, GetDis(v, u);
		pre(j, top, 1) {
			rep(k, 1, m) {
				if (ask[k] >= sta[j])
					ans[k] |= pd[ask[k] - sta[j]];
			}
		}
		pre(j, top, 1)
		tmp[++num] = sta[j], pd[sta[j]] = 1;
	}
	rep(i, 1, num) pd[tmp[i]] = 0;
}
void solve(int u) { // 以 u 为根的子树, 遍历所有未访问的子树
	vis[u] = pd[0] = 1;
	Calc(u);
	for (int i = C.h[u]; i != -1; i = C.e[i].nx) {
		int v = C.e[i].v;
		if (vis[v])
			continue;
		dp[0] = INT_MAX, sum = size[v], root = 0;
		GetFocus(v, 0), solve(root);
	}
}
void work() {
	cin >> m >> m;
	dp[0] = sum = m;
	for (int i = 1; i < m; ++i) {
		int u, v, w;
		cin >> u >> v >> w;
		C.AddEdge(u, v, w);
		C.AddEdge(v, u, w);
	}
	rep(i, 1, m)
	cin >> ask[i];
	GetFocus(1, 0);
	solve(root);
	rep(i, 1, m)
	cout << (ans[i] ? "yes\n" : "no\n");
}

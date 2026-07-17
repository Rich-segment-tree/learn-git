//负载平衡问题
#include <bits/stdc++.h>
using std::cin; using std::cout;
const int MAXN = 105;
const int MAXE = MAXN * 20;
struct Edge {
	int v, nx, cap, cost;
} e[MAXE];
int h[MAXN], idx;
void AddEdge(int u, int v, int w, int c) {
	e[idx] = {v, h[u], w, c}, h[u] = idx++;
	e[idx] = {u, h[v], 0, -c}, h[v] = idx++;
}
int n, sum, a_, a[MAXN];
int s, t;
int dis[MAXN];
bool inque[MAXN];
bool Spfa() {
	memset(dis, 0x3f, sizeof dis);
	memset(inque, 0, sizeof inque);
	std::queue<int> q; q.push(s); dis[s] = 0; inque[s] = 1;
	while (!q.empty()) {
		int u = q.front(); q.pop();
		//	cout << u << '\n';
		inque[u] = 0;
		for (int i = h[u]; ~i; i = e[i].nx) {
			int v = e[i].v, cost = e[i].cost;
			if (dis[v] > dis[u] + cost && e[i].cap) {
				dis[v] = dis[u] + cost;
				if (!inque[v]) q.push(v), inque[v] = 1;
			}
		}
	}
	return dis[t] != 0x3f3f3f3f;
}
int ans1, ans2;
bool vis[MAXN];
int Dfs(int u, int flow) {
	if (u == t || !flow) return flow;
	vis[u] = 1;
	int res = 0;
	for (int i = h[u]; ~i; i = e[i].nx) {
		int v = e[i].v, cost = e[i].cost;
		if (dis[v] == dis[u] + cost && e[i].cap && !vis[v]) {
			int x = Dfs(v, std::min(e[i].cap, flow));
			if (!x) continue;
			e[i].cap -= x; e[i ^ 1].cap += x;
			res += x, flow -= x; ans2 += x * cost;
			if (!flow) break;
		}
	}
	vis[u] = 0;
	return res;
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	memset(h, -1, sizeof h);
	cin >> n;
	for (int i = 1; i <= n; ++i)
		cin >> a[i], sum += a[i];
	a_ = sum / n;
	s = 0, t = n + 1;
	for (int i = 1; i <= n; ++i)
		AddEdge(s, i, a[i], 0);
	for (int i = 1; i < n; ++i) {
		AddEdge(i, i + 1, 0x3f3f3f3f, 1);
		AddEdge(i + 1, i, 0x3f3f3f3f, 1);
	}
	AddEdge(1, n, 0x3f3f3f3f, 1);
	AddEdge(n, 1, 0x3f3f3f3f, 1);
	for (int i = 1; i <= n; ++i) AddEdge(i, t, a_, 0);
	while (Spfa()) {
		memset(vis, 0, sizeof vis);
		ans1 += Dfs(s, 0x3f3f3f3f);
	}
	cout << ans2;
	return 0;
}

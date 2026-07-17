// 方格取数加强版
#include <bits/stdc++.h>
using std::cin; using std::cout;
const int MAXN = 55, inf = 0x3f3f3f3f;
const int MAXP = MAXN * MAXN * 2, MAXE = MAXP * 8;
int n, k, s, t;
int Id(int i, int j) { return (i - 1) * n + j; }
struct Edge {
	int v, nx, flow, cap, cost;
} e[MAXE];
int h[MAXP], idx;
void AddEdge(int u, int v, int w, int c) {
	e[idx] = {v, h[u], 0, w, c}, h[u] = idx++;
	e[idx] = {u, h[v], w, 0, -c}, h[v] = idx++;
}
int dis[MAXP], viscnt[MAXP];
bool inque[MAXP];
bool Spfa() {
	memset(dis, 0x3f, sizeof dis);
	memset(viscnt, 0, sizeof viscnt);
	std::queue<int> q; q.push(s); dis[s] = 0, inque[s] = true;
	while (!q.empty()) {
		int u = q.front(); q.pop();
		++viscnt[u]; inque[u] = false;
		if (viscnt[u] > MAXP) return false;
		for (int i = h[u]; ~i; i = e[i].nx) {
			int v = e[i].v, cost = e[i].cost;
			if (dis[v] > dis[u] + cost && e[i].cap) {
				dis[v] = dis[u] + cost;
				if (!inque[v]) q.push(v), inque[v] = 1;
			}
		}
	}
	return dis[t] != inf;
}
int ans1, ans2;
bool vis[MAXP];
int lst[MAXP];
int Dfs(int u, int flow) {
	if (u == t || !flow) return flow;
	vis[u] = true;
	int res = 0;
	for (int &i = lst[u]; ~i; i = e[i].nx) {
		int v = e[i].v, cost = e[i].cost;
		if (!vis[v] && e[i].cap && dis[v] == dis[u] + cost) {
			int x = Dfs(v, std::min(flow, e[i].cap));
			if (!x) continue;
			e[i].cap -= x; e[i].flow += x;
			e[i ^ 1].cap += x; e[i ^ 1].flow -= x;
			res += x, flow -= x;
			ans2 += x * cost;
			if (!flow) break;
		}
	}
	return res;
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	memset(h, -1, sizeof h);
	cin >> n >> k;
	s = 0, t = n * n * 2 + 1;
	for (int i = 1; i <= n; ++i) {
		for (int j = 1; j <= n; ++j) {
			int x; cin >> x;
			AddEdge(Id(i, j), Id(i, j) + n * n, 1, -x);
			AddEdge(Id(i, j), Id(i, j) + n * n, inf, 0);
			if (i != n) AddEdge(Id(i, j) + n * n, Id(i + 1, j), inf, 0);
			if (j != n) AddEdge(Id(i, j) + n * n, Id(i, j + 1), inf, 0);
		}
	}
	AddEdge(s, Id(1, 1), k, 0);
	AddEdge(Id(n, n) + n * n, t, inf, 0);
	while (Spfa()) {
		memset(vis, 0, sizeof vis);
		memcpy(lst, h, sizeof h);
		ans1 += Dfs(s, k);
	}
	cout << -ans2;
	return 0;
}

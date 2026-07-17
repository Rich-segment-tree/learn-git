// 深海机器人问题
#include <bits/stdc++.h>
using std::cin; using std::cout;
const int MAXN = 20, inf = 0x3f3f3f3f;
const int MAXP = MAXN * MAXN, MAXA = 6;
const int MAXE = 1e6;
int a, b, p, q, s, t;
int Id(int i, int j) { return i * (q + 1) + j + 1; }
struct Edge {
	int v, nx, cap, cost;
} e[MAXE];
int h[MAXP], idx;
void AddEdge(int u, int v, int w, int c) {
	e[idx] = {v, h[u], w, c}, h[u] = idx++;
	e[idx] = {u, h[v], 0, -c}, h[v] = idx++;
}

int dis[MAXP];
bool inque[MAXP];
bool Spfa() {
	memset(dis, 0x3f, sizeof dis);
	memset(inque, 0, sizeof inque);
	std::queue<int> q; q.push(s);
	dis[s] = 0; inque[s] = 1;
	while (!q.empty()) {
		int u = q.front(); q.pop();
		inque[u] = 0;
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
int lst[MAXP];
long long ans2;
bool vis[MAXP];
int Dfs(int u, int flow) {
	if (u == t || !flow) return flow;
	vis[u] = 1;
	int res = 0;
	for (int &i = lst[u]; ~i; i = e[i].nx) {
		int v = e[i].v, cost = e[i].cost;
		if (dis[v] == dis[u] + cost && e[i].cap && !vis[v]) {
			int x = Dfs(v, std::min(e[i].cap, flow));
			if (!x) continue;
			e[i].cap -= x; e[i ^ 1].cap += x;
			res += x; flow -= x; ans2 += (long long)x * cost;
			if (!flow) break;
		}
	}
	vis[u] = 0;
	return res;
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	memset(h, -1, sizeof h);
	cin >> a >> b >> p >> q;
	s = 0, t = (p + 1) * (q + 1) + 5;
	for (int i = 0; i <= p; ++i) {
		for (int j = 0; j < q; ++j) {
			int v; cin >> v;
			AddEdge(Id(i, j), Id(i, j + 1), 1, -v);
			AddEdge(Id(i, j), Id(i, j + 1), inf, 0);
		}
	}
	for (int i = 0; i <= q; ++i) {
		for (int j = 0; j < p; ++j) {
			int v; cin >> v;
			AddEdge(Id(j, i), Id(j + 1, i), 1, -v);
			AddEdge(Id(j, i), Id(j + 1, i), inf, 0);
		}
	}
	for (int i = 1; i <= a; ++i) {
		int k, x, y; cin >> k >> x >> y;
		AddEdge(s, Id(x, y), k, 0);
	}
	for (int i = 1; i <= b; ++i) {
		int r, x, y; cin >> r >> x >> y;
		AddEdge(Id(x, y), t, r, 0);
	}
	int ans1 = 0;
	while (Spfa()) {
		memcpy(lst, h, sizeof lst);
		memset(vis, 0, sizeof vis);
		ans1 += Dfs(s, inf);
	}
	cout << -ans2;
	return 0;
}

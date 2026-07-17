// [SHOI2010] 最小生成树
#include <bits/stdc++.h>
using std::cin; using std::cout;
const int MAXN = 505, MAXM = 805;
const int MAXE = MAXM << 2;
int n, m, lab;
struct Edge {
	int v, nx, cap;
} e[MAXE];
int h[MAXN], idx;
void AddEdge(int u, int v, int w) {
	e[idx] = {v, h[u], w}, h[u] = idx++;
	e[idx] = {u, h[v], 0}, h[v] = idx++;
}
int s, t;
int dep[MAXN];
bool Bfs() {
	memset(dep, 0, sizeof dep);
	std::queue<int> q; dep[s] = 1; q.push(s);
	while (!q.empty()) {
		int u = q.front(); q.pop();
		for (int i = h[u]; ~i; i = e[i].nx) {
			int v = e[i].v;
			if (!dep[v] && e[i].cap) {
				dep[v] = dep[u] + 1;
				q.push(v);
			}
		}
	}
	return dep[t] != 0;
}
int lst[MAXN];
int Dfs(int u, int flow) {
	if (u == t || !flow) return flow;
	int res = 0;
	for (int &i = lst[u]; ~i; i = e[i].nx) {
		int v = e[i].v;
		if (dep[v] == dep[u] + 1 && e[i].cap) {
			int tmp = Dfs(v, std::min(flow, e[i].cap));
			if (!tmp) continue;
			e[i].cap -= tmp;
			e[i ^ 1].cap += tmp;
			res += tmp; flow -= tmp;
			if (!flow) break;
		}
	}
	return res;
}
int from[MAXM], to[MAXM], w[MAXM];
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	memset(h, -1, sizeof h);
	cin >> n >> m >> lab;
	for (int i = 1; i <= m; ++i)
		cin >> from[i] >> to[i] >> w[i];
	for (int i = 1; i <= m; ++i) {
		if (w[i] > w[lab] || i == lab) continue;
		AddEdge(from[i], to[i], w[lab] - w[i] + 1);
		AddEdge(to[i], from[i], w[lab] - w[i] + 1);
	}
	s = from[lab], t = to[lab];
	int ans = 0;
	while (Bfs()) {
		memcpy(lst, h, sizeof h);
		ans += Dfs(s, 0x3f3f3f3f);
	}
	cout << ans;
	return 0;
}

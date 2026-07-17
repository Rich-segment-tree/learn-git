// [JSOI2015] 圈地
#include <bits/stdc++.h>
using std::cin; using std::cout;
const int MAXN = 210;
const int MAXP = MAXN * MAXN, MAXE = MAXN * MAXN * 10;
int n, m;
int s, t, sum;
int Id(int i, int j) { return (i - 1) * m + j; }
struct Edge {
	int v, nx;
	int flow, cap;
} e[MAXE];
int h[MAXP], idx;
void AddEdge(int u, int v, int w) {
	e[idx] = {v, h[u], 0, w}, h[u] = idx++;
	e[idx] = {u, h[v], w, 0}, h[v] = idx++;
}
int dep[MAXP];
bool Bfs() {
	memset(dep, 0, sizeof dep);
	std::queue<int> q; q.push(s); dep[s] = 1;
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
int lst[MAXP];
int Dfs(int u, int flow) {
	if (u == t || !flow) return flow;
	int res = 0;
	for (int &i = lst[u]; ~i; i = e[i].nx) {
		int v = e[i].v;
		if (dep[v] == dep[u] + 1 && e[i].cap) {
			int tmp = Dfs(v, std::min(flow, e[i].cap));
			if (!tmp) continue;
			e[i].cap -= tmp; e[i].flow += tmp;
			e[i ^ 1].cap += tmp; e[i ^ 1].flow -= tmp;
			res += tmp; flow -= tmp;
			if (!flow) break;
		}
	}
	return res;
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	memset(h, -1, sizeof h);
	cin >> n >> m;
	s = 0, t = n * m + 1;
	for (int i = 1; i <= n; ++i) {
		for (int j = 1; j <= m; ++j) {
			int a; cin >> a;
			if (a > 0) AddEdge(s, Id(i, j), a);
			if (a < 0) AddEdge(Id(i, j), t, -a);
			sum += abs(a);
		}
	}
	for (int i = 1; i < n; ++i) {
		for (int j = 1; j <= m; ++j) {
			int a; cin >> a;
			AddEdge(Id(i, j), Id(i + 1, j), a);
			AddEdge(Id(i + 1, j), Id(i, j), a);
		}
	}
	for (int i = 1; i <= n; ++i) {
		for (int j = 1; j < m; ++j) {
			int a; cin >> a;
			AddEdge(Id(i, j), Id(i, j + 1), a);
			AddEdge(Id(i, j + 1), Id(i, j), a);
		}
	}
	int ans = 0;
	while (Bfs()) {
		for (int i = 0; i <= t; ++i) lst[i] = h[i];
		ans += Dfs(s, 0x3f3f3f3f);
	}
	cout << sum - ans;
	return 0;
}

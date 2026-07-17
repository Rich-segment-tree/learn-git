//方格取数问题
#include <bits/stdc++.h>
using std::cin; using std::cout;
const int MAXN = 110, inf = 0x7f7f7f7f;
const int MAXP = MAXN * MAXN, MAXE = MAXN * MAXN * 10;
int n, m, s, t;
int Id(int i, int j) { return (i - 1) * n + j; }
struct Edge {
	int v, nx, flow, cap;
} e[MAXE];
int h[MAXP], idx;
void AddEdge(int u, int v, int w) {
	e[idx] = {v, h[u], 0, w}; h[u] = idx++;
	e[idx] = {u, h[v], w, 0}; h[v] = idx++;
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
int sum;
int dx[] = {0, 1, 0, -1};
int dy[] = {1, 0, -1, 0};
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	memset(h, -1, sizeof h);
	cin >> m >> n;
	s = 0, t = n * m + 1;
	for (int i = 1; i <= m; ++i) {
		for (int j = 1; j <= n; ++j) {
			int a; cin >> a; sum += a;
			if ((i + j) % 2) AddEdge(s, Id(i, j), a);
			else AddEdge(Id(i, j), t, a);
		}
	}
	for (int i = 1; i <= m; ++i) {
		for (int j = 1; j <= n; ++j) {
			if ((i + j) % 2 == 0) continue;
			for (int d = 0; d < 4; ++d) {
				int ni = i + dx[d];
				int nj = j + dy[d];
				if (ni < 1 || ni > m || nj < 1 || nj > n) continue;
				AddEdge(Id(i, j), Id(ni, nj), inf);
			}
		}
	}
	int ans = 0;
	while (Bfs()) {
		memcpy(lst, h, sizeof h);
		ans += Dfs(s, inf);
	}
	cout << sum - ans;
	return 0;
}

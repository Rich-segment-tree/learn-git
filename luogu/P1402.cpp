//酒店之王
#include <bits/stdc++.h>
using std::cin; using std::cout;
using ll = long long;
const int MAXN = 100 + 10;
int n, p, q;
int s, t;
struct Edge {
	int v, nx;
	int flow, cap;
} e[(MAXN * MAXN * 2 + 3 * MAXN) * 2];
int h[MAXN * 4], idx;
void AddEdge(int u, int v, int w) {
	e[idx] = {v, h[u], 0, w}, h[u] = idx++;
	e[idx] = {u, h[v], w, 0}, h[v] = idx++;
}
int dep[MAXN * 4];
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
int lst[MAXN * 4];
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
	cin >> n >> p >> q;
	s = 0, t = p + n + n + q + 1;
	for (int i = 1; i <= n; ++i) {
		for (int j = 1; j <= p; ++j) {
			int x; cin >> x;
			if (!x) continue;
			AddEdge(j, p + i, 1);
		}
	}
	for (int i = 1; i <= n; ++i) {
		for (int j = 1; j <= q; ++j) {
			int x; cin >> x;
			if (!x) continue;
			AddEdge(n + p + i, p + 2 * n + j, 1);
		}
	}
	for (int i = 1; i <= p; ++i) AddEdge(s, i, 1);
	for (int i = 1; i <= n; ++i)
		AddEdge(p + i, p + n + i, 1);
	for (int i = 1; i <= q; ++i)
		AddEdge(p + 2 * n + i, t, 1);
	int ans = 0;
	while (Bfs()) {
		for (int i = 0; i <= t; ++i) lst[i] = h[i];
		ans += Dfs(s, 0x3f3f3f3f);
	}
	cout << ans;
	return 0;
}

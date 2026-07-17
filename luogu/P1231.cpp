// 教辅的组成
#include <bits/stdc++.h>
using std::cin; using std::cout;
using ll = long long;
const int MAXN = 1e4 + 10, MAXM = 2e4 + 10;
const int inf = 0x3f3f3f3f;
int n1, n2, n3, m1, m2;
int s, t;
struct Edge {
	int v, nx;
	int flow, cap;
} e[(MAXN * 3 + MAXM * 2) * 2];
int h[MAXN * 6], idx;
void AddEdge(int u, int v, int w) {
	e[idx] = {v, h[u], 0, w}, h[u] = idx++;
	e[idx] = {u, h[v], w, 0}, h[v] = idx++;
}
int dep[MAXN * 6];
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
int lst[MAXN * 6];
int Dfs(int u, int flow) {
	if (u == t || !flow) return flow;
	int res = 0;
	for (int &i = lst[u]; ~i; i = e[i].nx) {
		int v = e[i].v;
		if (dep[v] == dep[u] + 1 && e[i].cap) {
			int tmp = Dfs(v, std::min(flow, e[i].cap));
			if (tmp) {
				e[i].cap -= tmp; e[i].flow += tmp;
				e[i ^ 1].cap += tmp; e[i ^ 1].flow -= tmp;
				res += tmp;
				flow -= tmp;
			}
			if (!flow) break;
		}
	}
	return res;
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	memset(h, -1, sizeof h);
	cin >> n1 >> n2 >> n3;
	s = 0, t = n1 * 2 + n2 + n3 + 1;
	cin >> m1;
	for (int i = 1; i <= m1; ++i) {
		int x, y; cin >> x >> y;
		AddEdge(y, n2 + x, 1);
	}
	cin >> m2;
	for (int i = 1; i <= m2; ++i) {
		int x, y; cin >> x >> y;
		AddEdge(n1 + n2 + x, n1 * 2 + n2 + y, 1);
	}
	for (int i = 1; i <= n2; ++i)
		AddEdge(s, i, 1);
	for (int i = 1; i <= n1; ++i)
		AddEdge(n2 + i, n1 + n2 + i, 1);
	for (int i = 1; i <= n3; ++i)
		AddEdge(n1 * 2 + n2 + i, t, 1);
	int ans = 0;
	while (Bfs()) {
		for (int i = 0; i <= t; ++i) lst[i] = h[i];
		ans += Dfs(s, inf);
	}
	cout << ans;
	return 0;
}

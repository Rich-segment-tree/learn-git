// [SHOI2007] 善意的投票 / [JLOI2010] 冠军调查
#include <bits/stdc++.h>
using std::cin; using std::cout;
const int MAXN = 300 + 10, MAXM = (MAXN - 1) * MAXN / 2;
int n, m;
int s, t;
struct Edge {
	int v, nx;
	int flow, cap;
} e[(MAXN + MAXM * 2) * 2];
int h[MAXN], idx;
void AddEdge(int u, int v, int w) {
	e[idx] = {v, h[u], 0, w}, h[u] = idx++;
	e[idx] = {u, h[v], w, 0}, h[v] = idx++;
}
int dep[MAXN];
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
int lst[MAXN];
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
	s = 0, t = n + 1;
	for (int i = 1; i <= n; ++i) {
		int x; cin >> x;
		if (x == 1) AddEdge(s, i, 1);
		else AddEdge(i, t, 1);
	}
	for (int i = 1; i <= m; ++i) {
		int x, y; cin >> x >> y;
		AddEdge(x, y, 1);
		AddEdge(y, x, 1);
	}
	int ans = 0;
	while (Bfs()) {
		for (int i = 0; i <= t; ++i) lst[i] = h[i];
		ans += Dfs(s, 0x3f3f3f3f);
	}
	cout << ans;
	return 0;
}

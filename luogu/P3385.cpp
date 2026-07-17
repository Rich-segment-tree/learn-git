#include <bits/stdc++.h>
using ll = long long;
using std::cin;
using std::cout;
using std::max;
using std::min;
using std::swap;

const int MAXN = 2e3 + 10, MAXM = 3e3 + 10;
struct Edge {
	int v, w, nx;
} e[MAXM << 1];
int h[MAXN], idx;
void AddEdge(int u, int v, int w) {
	e[idx] = {v, w, h[u]};
	h[u] = idx++;
}
int n, m;
ll dis[MAXN];
int vis[MAXN];
bool inque[MAXN];
void Solve() {
	cin >> n >> m;
	for (int i = 1; i <= m; ++i) {
		int u, v, w;; cin >> u >> v >> w;
		if (w >= 0) AddEdge(u, v, w), AddEdge(v, u, w);
		else AddEdge(u, v, w);
	}
	std::queue<int> q;
	q.push(1); inque[1] = 1;
	dis[1] = 0;
	while (!q.empty()) {
		int u = q.front(); q.pop();
		inque[u] = 0;
		++vis[u];
		if (vis[u] >= n) {
			cout << "YES\n";
			return;
		}
		for (int i = h[u]; ~i; i = e[i].nx) {
			int v = e[i].v, w = e[i].w;
			if (dis[v] > dis[u] + w) {
				dis[v] = dis[u] + w;
				if (!inque[v]) q.push(v), inque[v] = 1;
			}
		}
	}
	cout << "NO\n";
}
void Clear() {
	memset(h, -1, sizeof h);
	idx = 0;
	memset(dis, 0x3f, sizeof dis);
	memset(vis, 0, sizeof vis);
	memset(inque, 0, sizeof inque);
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	int t; cin >> t;
	while (t--)
		Clear(), Solve();
	return 0;
}

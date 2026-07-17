#include <bits/stdc++.h>
using std::cin; using std::cout;
using ll = long long;

const int MAXN = 5e3 + 5, MAXM = 5e4 + 5;
const int MAXP = MAXN, MAXE = MAXM * 2;
const int inf = 0x3f3f3f3f;
int n, m, s, t;
struct Chain {
	struct Edge {
		int v, nx;
		int cap, cost;
	} e[MAXE];
	int h[MAXP], idx;
	Chain() { memset(h, -1, sizeof h), idx = 0; }
	void AddEdge(int u, int v, int w, int c) {
		e[idx] = {v, h[u], w, c}; h[u] = idx++;
		e[idx] = {u, h[v], 0, -c}; h[v] = idx++;
	}
} C;
int dis[MAXP];
bool inq[MAXP];
bool Spfa() {
	memset(dis, 0x3f, sizeof dis);
	std::queue<int> q; q.push(s); dis[s] = 0;
	while (!q.empty()) {
		int u = q.front(); q.pop();
		inq[u] = false;
		for (int i = C.h[u]; ~i; i = C.e[i].nx) {
			int &v = C.e[i].v, &c = C.e[i].cost, &cap = C.e[i].cap;
			if (cap && dis[v] > dis[u] + c) {
				dis[v] = dis[u] + c;
				if (!inq[v]) q.push(v), inq[v] = true;
			}
		}
	}
	return dis[t] != inf;
}
int lst[MAXP];
bool vis[MAXP];
int ans2;
int Dfs(int u, int flow) {
	if (u == t || !flow) return flow;
	vis[u] = true;
	int res = 0;
	for (int &i = lst[u]; ~i; i = C.e[i].nx) {
		int &v = C.e[i].v, &c = C.e[i].cost, &cap = C.e[i].cap;
		if (!vis[v] && dis[v] == dis[u] + c && cap) {
			int x = Dfs(v, std::min(cap, flow));
			if (x) {
				cap -= x;
				C.e[i ^ 1].cap += x;
				res += x;
				ans2 += x * c;
				flow -= x;
				if (!flow) break;
			}
		}
	}
	if (!res) dis[u] = 0;
	return res;
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m >> s >> t;
	for (int i = 1; i <= m; ++i) {
		int u, v, w, c; cin >> u >> v >> w >> c;
		C.AddEdge(u, v, w, c);
	}
	ll ans = 0;
	while (Spfa()) {
		for (int i = 1; i <= n; ++i) lst[i] = C.h[i];
		memset(vis, 0, sizeof vis);
		ans += Dfs(s, inf);
	}
	cout << ans << ' ' << ans2;
	return 0;
}


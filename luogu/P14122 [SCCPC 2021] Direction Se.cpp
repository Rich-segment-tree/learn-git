#include <bits/stdc++.h>
using std::cin; using std::cout;
using ll = long long;

const int MAXN = 305;
const int MAXP = MAXN << 1, MAXE = (MAXN * 5) << 1;
const int inf = 0x3f3f3f3f;
int n, m, a[MAXN], u[MAXN], v[MAXN];
int s, t;
struct Chain {
	struct Edge {
		int v, nx, cap, cost;
	} e[MAXE];
	int h[MAXP], idx;
	Chain() { Clear(); }
	void Clear() {
		memset(h, -1, sizeof h);
		idx = 0;
	}
	void AddEdge(int u, int v, int w, int c) {
		e[idx] = {v, h[u], w, c}, h[u] = idx++;
		e[idx] = {u, h[v], 0, -c}, h[v] = idx++;
	}
} C;
int dis[MAXP];
bool inq[MAXP];
bool Spfa() {
	memset(dis, 0x3f, sizeof dis);
	memset(inq, 0, sizeof inq);
	std::queue<int> q; q.push(s);
	dis[s] = 0; inq[s] = true;
	while (!q.empty()) {
		int u = q.front(); q.pop();
		inq[u] = false;
		for (int i = C.h[u]; ~i; i = C.e[i].nx) {
			int &v = C.e[i].v, &cap = C.e[i].cap, &c = C.e[i].cost;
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
int ans1, ans2;
int Dfs(int u, int flow) {
	if (u == t || !flow) return flow;
	int res = 0;
	vis[u] = true;
	for (int &i = lst[u]; ~i; i = C.e[i].nx) {
		int &v = C.e[i].v, &cap = C.e[i].cap, &c = C.e[i].cost;
		if (!vis[v] && cap && dis[v] == dis[u] + c) {
			int x = Dfs(v, std::min(cap, flow));
			if (x) {
				cap -= x; C.e[i ^ 1].cap += x;
				res += x, ans2 += x * c, flow -= x;
				if (!flow) break;
			}
		}
	}
	return res;
}
void Solve() {
	cin >> n >> m;
	s = 0, t = n + m + 1;
	for (int i = 1; i <= n; ++i) {
		cin >> a[i];
		C.AddEdge(m + i, t, a[i], 0);
		C.AddEdge(m + i, t, inf, 1);
	}

	for (int i = 1; i <= m; ++i) {
		cin >> u[i] >> v[i];
		C.AddEdge(s, i, 1, 0);
		C.AddEdge(i, m + u[i], 1, 0);
		C.AddEdge(i, m + v[i], 1, 0);
	}
	while (Spfa()) {
		memset(vis, 0, sizeof vis);
		for (int i = 0; i <= t; ++i) lst[i] = C.h[i];
		ans1 += Dfs(s, inf);
	}
	cout << ans2 << '\n';
	for (int u = 1; u <= m; ++u) {
		for (int i = C.h[u]; ~i; i = C.e[i].nx) {
			int &v = C.e[i].v;
			if (v != s && C.e[i].cap == 0) {
				if (v == ::v[u] + m) cout << 0;
				else cout << 1;
				break;
			}
		}
	}
	cout << '\n';
}
void Clear() {
	ans1 = ans2 = 0;
	C.Clear();
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	int t; cin >> t;
	while (t--) Solve(), Clear();

	return 0;
}

#include <bits/stdc++.h>
using ll = long long;
using std::cin;
using std::cout;
using std::max;
using std::min;
using std::swap;

const int MAXN = 2e5 + 5, MAXM = 4e5 + 5;
int n, m, q, k, s;

struct Edge { int v, l; };
std::vector<Edge> g[MAXN];
ll dis[MAXN << 1];
bool vis[MAXN];
struct Node {
	int name; ll dis;
	bool operator < (const Node &oth) const {
		return oth.dis < dis;
	}
};
void Dijkstra(int s) {
	memset(dis, 0x3f, sizeof dis);
	memset(vis, 0, sizeof vis);
	std::priority_queue<Node> q;
	dis[s] = 0;
	q.push({s, 0});
	while (!q.empty()) {
		int u = q.top().name; q.pop();
		if (vis[u]) continue;
		vis[u] = 1;
		for (auto tmp : g[u]) {
			int v = tmp.v, w = tmp.l;
			if (dis[v] > dis[u] + w) {
				dis[v] = dis[u] + w;
				if (!vis[v]) q.push({v, dis[v]});
			}
		}
	}
}
int cnt;
int height[MAXN << 1];
std::vector<int> G[MAXN << 1];
struct UnionFind {
	int fa[MAXN << 1];
	void Clear(int n) {
		for (int i = 0; i <= n; ++i) fa[i] = i;
	}
	int Find(int x) { return (x == fa[x] ? x : fa[x] = Find(fa[x])); }
	bool Merge(int x, int y, int a) {
		x = Find(x), y = Find(y);
		if (x == y) return false;
		++cnt;
		fa[x] = fa[y] = cnt;
		height[cnt] = a;
		G[cnt].push_back(x);
		G[cnt].push_back(y);
		G[y].push_back(cnt);
		G[x].push_back(cnt);
		return true;
	}
} U;
struct Edge1 {
	int u, v, l, a;
} e[MAXM];
void Kruskal() {
	std::sort(e + 1, e + m + 1, [&](Edge1 & x, Edge1 & y) {
		return x.a > y.a;
	});
	int tot = 0;
	for (int i = 1; i <= m; ++i) {
		if (U.Merge(e[i].u, e[i].v, e[i].a))
			++tot;
		if (tot == n - 1) break;
	}
}
int fa[MAXN << 1][21];
void Dfs(int u, int f) {
	fa[u][0] = f;
	for (int s = 1; s <= 20; ++s) fa[u][s] = fa[fa[u][s - 1]][s - 1];
	for (int v : G[u]) {
		if (v == f) continue;
		Dfs(v, u);
		dis[u] = min(dis[u], dis[v]);
	}
}
void Init() {
	memset(e, 0, sizeof e);
	memset(height, 0, sizeof height);
	U.Clear(n << 1);
	for (int i = 1; i <= n; ++i) g[i].clear();
	for (int i = 1; i <= (n << 1); ++i) G[i].clear();
}
void Solve() {
	cin >> n >> m;
	Init();
	cnt = n;
	for (int i = 1, u, v, l, a; i <= m; ++i) {
		cin >> u >> v >> l >> a;
		e[i] = {u, v, l, a};
		g[u].push_back({v, l});
		g[v].push_back({u, l});
	}
	Dijkstra(1);
	Kruskal();
	Dfs(cnt, 0);
	cin >> q >> k >> s;
	ll ans = 0;
	while (q--) {
		int v0, p0; cin >> v0 >> p0;
		int v = (v0 + k * ans - 1) % n + 1;
		int p = (p0 + k * ans) % (s + 1);
		for (int i = 20; i >= 0; --i)
			if (fa[v][i] != 0 && height[fa[v][i]] > p)
				v = fa[v][i];
		ans = dis[v];
		cout << ans << '\n';
	}
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	int t; cin >> t;
	while (t--) Solve();
	return 0;
}

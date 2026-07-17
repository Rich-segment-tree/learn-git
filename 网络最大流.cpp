#include <bits/stdc++.h>
using std::cin; using std::cout;
using ll = long long;

const int MAXN = 205, MAXM = 5005;
const int MAXP = MAXN, MAXE = MAXM * 2;
const ll INF = 0x3f3f3f3f3f3f3f3fll;
int n, m, s, t;
struct Chain {
	struct Edge {
		int v, nx;
		ll cap;
	} e[MAXE];
	int h[MAXN], idx;
	Chain() { memset(h, -1, sizeof h), idx = 0; }
	void AddEdge(int u, int v, ll w) {
		if (!w) return; // 无容量直接跳过
		e[idx] = {v, h[u], w}; h[u] = idx++;
		e[idx] = {u, h[v], 0}; h[v] = idx++;
	}
} C;
int dep[MAXP];
bool Bfs() {
	memset(dep, 0, sizeof dep);
	std::queue<int> q; q.push(s); dep[s] = 1;
	while (!q.empty()) {
		int u = q.front(); q.pop();
		for (int i = C.h[u]; ~i; i = C.e[i].nx) {
			int &v = C.e[i].v; ll &cap = C.e[i].cap;
			if (!dep[v] && cap) {
				dep[v] = dep[u] + 1;
				if (v == t) return true; // 提前退出
				q.push(v);
			}
		}
	}
	return false;
}
int lst[MAXP];
ll Dfs(int u, ll flow) {
	if (u == t || !flow) return flow;
	ll res = 0;
	for (int &i = lst[u]; ~i; i = C.e[i].nx) {
		int &v = C.e[i].v; ll &cap = C.e[i].cap;
		if (dep[v] == dep[u] + 1 && cap) {
			ll x = Dfs(v, std::min(cap, flow));
			if (x) {
				cap -= x;
				C.e[i ^ 1].cap += x;
				res += x;
				flow -= x;
				if (!flow) break;
			}
		}
	}
	if (!res) dep[u] = 0; // 剪枝：标记为死点
	return res;
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m >> s >> t;
	for (int i = 1; i <= m; ++i) {
		int u, v, w; cin >> u >> v >> w;
		C.AddEdge(u, v, w);
	}
	ll ans = 0;
	while (Bfs()) {
		for (int i = 1; i <= n; ++i) lst[i] = C.h[i];
		ans += Dfs(s, INF);
	}
	cout << ans;
	return 0;
}


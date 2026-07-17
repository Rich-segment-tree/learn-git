// 【模板】网络最大流
#include <bits/stdc++.h>
using ll = long long;
using std::cin;
using std::cout;
const int MAXN = 205, MAXM = 5005 << 1;
int n, m, s, t;
struct Edge {
	int v;
	ll cap, flow;  // cap 剩余可行流量 flow 实际通过流量
	int nx;
} e[MAXM]; // MAXM！！
int h[MAXN], idx;
void AddEdge(int u, int v, ll w = 1) {
	e[idx] = {v, w, 0, h[u]};
	h[u] = idx++;
	e[idx] = {u, 0, w, h[v]}; // 反向边给了反悔的机制
	h[v] = idx++;
}
int lst[MAXN];
int dep[MAXN];
ll Dfs(int u, ll flow) { // 剩余分配总容量
	if (u == t || flow == 0) return flow;
	ll res = 0; // 实际分配容量
	for (int &i = lst[u]; i != -1; i = e[i].nx) {
		int v = e[i].v;
		if (dep[v] == dep[u] + 1 && e[i].cap) {
			ll tmp = Dfs(v, std::min(e[i].cap, flow));
			if (tmp) { // 可行
				e[i].cap -= tmp; e[i].flow += tmp; // 正向边加流减存量
				e[i ^ 1].cap += tmp; e[i ^ 1].flow -= tmp; // 反向边减流加存量
				res += tmp;
				flow -= tmp; // 剩余流量
			}
			if (flow == 0) break;
		}
	}
	return res;
}
bool bfs() {
	memset(dep, 0, sizeof dep);
	std::queue<int> q; q.push(s), dep[s] = 1;
	while (!q.empty()) {
		int u = q.front(); q.pop();
		for (int i = h[u]; i != -1; i = e[i].nx) {
			int v = e[i].v;
			if (!dep[v] && e[i].cap) { // 这个点还没分层并且有容量
				dep[v] = dep[u] + 1;
				q.push(v);
				if (v == t) return true;
			}
		}
	}
	return false;
}
int main() {
	memset(h, -1, sizeof h);
	cin >> n >> m >> s >> t;
	for (int i = 1; i <= m; ++i) {
		int u, v, w;
		cin >> u >> v >> w;
		AddEdge(u, v, w);
	}
	ll ans = 0;
	while (bfs()) {
		for (int i = 1; i <= n; ++i) lst[i] = h[i];
		ans += Dfs(s, 0x3f3f3f3f3f3f3f3fll);
	}
	cout << ans;
	return 0;
}

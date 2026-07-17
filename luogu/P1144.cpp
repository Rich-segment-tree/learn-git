//最短路计数
#include <bits/stdc++.h>
using namespace std;
#define il inline

const int N = 1000010, M = 2000010, MOD = 100003;
int n, m;
struct edge {
	int v, w, nxt;
} e[M << 1];
int head[N], idx;
il void add_edge(int u, int v) {
	e[++idx].v = v;
	e[idx].w = 1;
	e[idx].nxt = head[u];
	head[u] = idx;
	return;
}
struct node {
	int name, dis;
	il bool operator <(const node &x)const {
		return x.dis < dis;
	}
};
int dis[N], ans[N];
bool vis[N];
il void dijkstra(int s) {
	memset(dis, 0x3f, sizeof(dis));
	dis[s] = 0;
	priority_queue<node> p;
	p.push(node{s, 0});
	while (!p.empty()) {
		node tmp = p.top();
		p.pop();
		int u = tmp.name;
		if (vis[u]) continue;
		for (int i = head[u]; ~i; i = e[i].nxt) {
			int v = e[i].v, w = e[i].w;
			if (dis[v] > dis[u] + w) {
				dis[v] = dis[u] + w;
				ans[v] = ans[u];
				p.push(node{v, dis[v]});
			}
			else if (dis[v] == dis[u] + w)
				ans[v] += ans[u], ans[v] %= MOD;
		}
	}
}
int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	memset(head, -1, sizeof(head));
	ans[1] = 1;
	cin >> n >> m;
	for (int i = 1; i <= m; i++) {
		int x, y;
		cin >> x >> y;
		add_edge(x, y);
		add_edge(y, x);
	}
	dijkstra(1);
	for (int i = 1; i <= n; i++)
		cout << ans[i] << '\n';
	//	for (int i = 1; i <= n; i++)
	//	cout << dis[i] << ' ';
	return 0;
}

//【XR-3】核心城市
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef unsigned int uint;
typedef string str;
#define mem(a,b) memset(a,b,sizeof(a))
#define debug(x) cerr<<#x<<'='<<x<<' '
const int N = 100010;
int n, k;
template<int N, int M, typename t1 = int>
struct Chain_Forward_Star { //链式前向星
	struct edge {
		int v, nxt;
		t1 w;
	} e[M << 1];
	int head[N], idx;
	Chain_Forward_Star() {
		clear();
	}
	void clear() {
		memset(head, -1, sizeof(head));
		idx = 0;
	}
	void add_edge(int u, int v, t1 w = 1) {
		e[++idx] = edge{v, head[u], w};
		head[u] = idx;
	}
};
Chain_Forward_Star<N, N> C;
int dis[N];
int fa[N];
int max_dis;
int x, y;
void dfs(int u, int f) { //当前点,父亲
	if (max_dis < dis[u]) max_dis = dis[u], y = u;
	for (int i = C.head[u]; ~i; i = C.e[i].nxt) {
		int v = C.e[i].v;
		if (v == f) continue;
		dis[v] = dis[u] + 1;
		fa[v] = u;
		dfs(v, u);
	}
}
int max_dist[N];
void dfs2(int u, int f) {
	max_dist[u] = dis[u];
	for (int i = C.head[u]; ~i; i = C.e[i].nxt) {
		int v = C.e[i].v;
		if (v == f) continue;
		dis[v] = dis[u] + 1;
		fa[v] = u;
		dfs2(v, u);
		max_dist[u] = max(max_dist[u], max_dist[v]);
	}
}
int deplen[N];
int ans;
bool cmp(int a, int b) {
	return a > b;
}
int main() {
	//	ios::sync_with_stdio(0);
	//	cin.tie(0);
	//	cout.tie(0);
	cin >> n >> k;
	for (int i = 1, u, v; i < n; i++) {
		cin >> u >> v;
		C.add_edge(u, v);
		C.add_edge(v, u);
	}
	x = 1, y = 0, max_dis = 0;
	dfs(x, -1);
	mem(fa, 0);
	mem(dis, 0);
	max_dis = 0;
	dfs(y, -1);
	int p = y;
	for (int i = 1; i <= ((dis[y] + 1) / 2); i++, p = fa[p]);
	mem(fa, 0);
	mem(dis, 0);
	dfs2(p, -1);
	for (int i = 1; i <= n; i++)
		deplen[i] = max_dist[i] - dis[i];
	sort(deplen + 1, deplen + n + 1, cmp);
	for (int i = k + 1; i <= n; i++)
		ans = max(ans, deplen[i] + 1);
	cout << ans;
	return 0;
}

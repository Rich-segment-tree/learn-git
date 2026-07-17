//【模板】单源最短路径（弱化版）
#include <cstdio>
#include <queue>
using namespace std;
#define il inline
const int N = 1001, M = 500001, INT_MAX = 2147483647;
struct Edge {
	int to, w, Next;
} edge[M];
int idx, head[M];
int n, m, s;
int dis[M];
bool vis[M];
il void add_edge(int u, int v, int w) {
	edge[++idx].Next = head[u];
	edge[idx].to = v;
	edge[idx].w = w;
	head[u] = idx;
}
il void init() {
	for (int i = 1; i <= n; i++) {
		dis[i] = INT_MAX;
		vis[i] = 0;
	}
	dis[s] = 0;
}
il void spfa(int start) {
	init();
	queue<int> q;
	q.push(start);
	vis[start] = 1;
	while (!q.empty()) {
		int u = q.front();
		vis[u] = 0;
		q.pop();
		for (int i = head[u]; i; i = edge[i].Next) {
			int v = edge[i].to;
			int w = edge[i].w;
			if (dis[v] > dis[u] + w) {
				dis[v] = dis[u] + w;
				if (!vis[v]) {
					vis[v] = 1;
					q.push(v);
				}
			}
		}
	}
}
int main() {
	scanf("%d%d%d", &n, &m, &s);
	for (int i = 1, u, v, w; i <= m; i++) {
		scanf("%d%d%d", &u, &v, &w);
		add_edge(u, v, w);
	}
	spfa(s);
	for (int i = 1; i <= n; i++)
		printf("%d ", dis[i]);
	return 0;
}

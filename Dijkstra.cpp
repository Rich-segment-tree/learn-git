#include "headers/basic.h"
const int N = 10, M = 10;
ChainForwardStar<int> C;


int dis[N]; // 距离
bool vis[N]; // 标记
struct Node {
	int name, dis;
	bool operator < (const Node &x) const {
		return x.dis < dis;
	}
};
void Dijkstra(int s) { // 最短路
	Mem(dis, 0x3f); // 初始化最大值
	Mem(vis, 0);
	dis[s] = 0;
	priority_queue<Node> q;
	q.push({s, 0});
	while (!q.empty()) {
		int u = q.top().name;
		q.pop();
		if (vis[u]) continue;
		vis[u] = true;
		for (int i = C.h[u]; i != -1; i = C.e[i].nx) {
			int v = C.e[i].v, w = C.e[i].w;
			if (dis[u] + w < dis[v]) {
				dis[v] = dis[u] + w;
				if (!vis[v])
					q.push({v, dis[v]});
			}
		}
	}
}

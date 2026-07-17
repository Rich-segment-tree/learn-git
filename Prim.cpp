#include "headers/basic.h"
const int N = 10, M = 10;
ChainForwardStar<int> C;
int dis[N], m;
bool vis[N];
struct Node {
	int name, dis;
	bool operator < (const Node &x) const {
		return x.dis < dis;
	}
};
int Prim() {
	priority_queue<Node> pq;
	int res = 0, tot = 0;
	Mem(dis, 0x3f);
	Mem(vis, 0);
	dis[1] = 0;
	pq.push({1, 0});
	while (tot < m && !pq.empty()) {
		Node tmp = pq.top();
		pq.pop();
		int u = tmp.name;
		if (vis[u]) continue;
		vis[u] = true;
		++tot;
		res += tmp.dis;
		for (int i = C.h[u]; i != -1; i = C.e[i].nx) {
			int v = C.e[i].v, w = C.e[i].w;
			if (!vis[v] && dis[v] > w) {
				dis[v] = w;
				pq.push({v, w});
			}
		}
	}
	if (tot < m) return -1;
	return res;
}

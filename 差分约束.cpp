#include "headers/basic.h"
const int N = 10, M = 10;
int m;
ChainForwardStar<int> C;
int dis[N]; // 距离
int cnt[N]; // 入队次数
bool inque[N]; // 是否在队列里
bool Spfa(int s) { // 返回 true 则有负环
	Mem(dis, 0x3f);
	Mem(cnt, 0);
	Mem(inque, 0);
	queue<int> q;
	q.push(s);
	dis[s] = 0;
	inque[s] = true;
	++cnt[s];
	while (!q.empty()) {
		int u = q.front();
		q.pop();
		inque[u] = false;
		for (int i = C.h[u]; i != -1; i = C.e[i].nx) {
			int v = C.e[i].v, w = C.e[i].w;
			if (dis[v] > dis[u] + w) {
				dis[v] = dis[u] + w;
				if (inque[v]) continue;
				++cnt[v];
				if (cnt[v] >= m + 1) return true;
				q.push(v);
				inque[v] = true;
			}
		}
	}
	return false;
}

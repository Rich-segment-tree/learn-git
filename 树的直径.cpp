#include "headers/basic.h"
const int N = 10, M = 10;
ChainForwardStar<int> C;
int dis[N]; // 到 u 点的距离
int max_dis;
int p; // 最远点储存在 p
void Dfs1(int u, int f) {//当前点, 父亲
	for (int i = C.h[u]; i != -1; i = C.e[i].nx) {
		int v = C.e[i].v, w = C.e[i].w;
		if (v == f) continue;
		dis[v] = dis[u] + w;
		if (dis[v] > max_dis) {
			max_dis = dis[v];
			p = v;
		}
		Dfs1(v, u);
	}
}
void find_diameter() { // x, y 是直径, max_dis 为直径的长度
	Dfs1(1, 0);
	int x = p;
	max_dis = 0;
	dis[p] = 0;
	Dfs1(x, -1);
	int y = p;
}

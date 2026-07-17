#include "headers/basic.h"
const int N = 10, M = 10;
ChainForwardStar<int> C;
int dfn[N], low[N], timestamp;
bool cutv[N]; // 是否是割点
void Tarjan(int u, int fa) {
	dfn[u] = low[u] = ++timestamp;
	int son = 0;
	for (int i = C.h[u]; i != -1; i = C.e[i].nx) {
		int v = C.e[i].v;
		if (v == fa) continue;
		if (dfn[v] == 0) {
			++son;
			Tarjan(v, u);
			low[u] = min(low[u], low[v]);
			if (fa != 0 && low[v] >= dfn[u])
				cutv[u] = true;
		}
		else low[u] = min(low[u], dfn[v]);
	}
	if (fa == 0 && son >= 2) cutv[u] = true;
}

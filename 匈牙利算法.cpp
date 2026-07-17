#include "headers/basic.h"
const int N = 10, M = 10;
ChainForwardStar<int> C;
int match[N], n;
bool vis[N];
bool Dfs(int u) {
	for (int i = C.h[u]; i != -1; i = C.e[i].nx) {
		int v = C.e[i].v;
		if (vis[v]) continue;
		vis[v] = true;
		if (!match[v] || Dfs(match[v])) {
			match[v] = u;
			return true;
		}
	}
	return false;
}

int FindMaxMatching() {
	int matching = 0;
	rep(i, 1, n) {
		Mem(vis, 0);
		if (Dfs(i))
			++matching;
	}
	return matching;
}

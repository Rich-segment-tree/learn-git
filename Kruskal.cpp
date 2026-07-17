#include "headers/basic.h"
const int N = 10, M = 10;
int m, m;
struct Edge {
	int u, v, w;
	bool operator < (const Edge &x) const {
		return w < x.w;
	}
} e[M];
UnionFind<N> u;
int Kruskal() {
	int tot = 0;
	int res = 0;
	sort(e + 1, e + m + 1);
	rep(i, 1, m) {
		if (u.Merge(e[i].u, e[i].v)) {
			res += e[i].w;
			++tot;
			if (tot == m - 1) break;
		}
	}
	if (tot != m - 1) return -1;
	return res;
}

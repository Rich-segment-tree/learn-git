#include "headers/basic.h"
const int N = 10, M = 10;
int m;
int in[N];
int res[N], cnt;
ChainForwardStar < int, N, M << 1 > C;
bool Topo() { // 返回 true 有环, 返回 false 无环
	queue<int> q;
	rep(i, 1, m) {
		if (in[i] == 0) {
			q.push(i);
			res[++cnt] = i;
		}
	}
	while (!q.empty()) {
		int u = q.front();
		q.pop();
		for (int i = C.h[u]; i != -1; i = C.e[i].nx) {
			int v = C.e[i].v;
			--in[v];
			if (in[v] == 0) {
				q.push(v);
				res[++cnt] = v;
			}
		}
	}
	if (cnt < m) return true;
	return false;
}

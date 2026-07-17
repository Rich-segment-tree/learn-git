#include "headers/basic.h"
const int N = 10, M = 10;
ChainForwardStar<int> C;
int dfn[N], low[N], timestamp;
stack<int> stk;
bool instk[N];
int sccid[N], cnt, sz[N];
void Tarjan(int u) {
	dfn[u] = low[u] = ++timestamp;
	stk.push(u);
	instk[u] = true;
	for (int i = C.h[u]; i != -1; i = C.e[i].nx) {
		int v = C.e[i].v;
		if (dfn[v] == 0) {
			Tarjan(v);
			low[u] = min(low[u], low[v]);
		}
		else if (instk[v])
			low[u] = min(low[u], dfn[v]);
	}
	if (dfn[u] == low[u]) {
		++cnt;
		int x;
		do {
			x = stk.top(); stk.pop();
			sccid[x] = cnt;
			++sz[cnt];
			instk[x] = false;
		} while (x != u);
	}
}

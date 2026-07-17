//【模板】边双连通分量
#include "headers/basic.h"
const int N = 5e5 + 10, M = 2e6 + 10;
ChainForwardStar<int> C;
stack<int> stk;
int dfn[N], low[N], timestamp;
int bccid[N], cnt, size[N];
bool cutbri[M << 1];
vector<int> bcc[M << 1];
int n, m;
void Tarjan(int u, int fae) {
	dfn[u] = low[u] = ++timestamp;
	stk.push(u);
	for (int i = C.h[u]; i != -1; i = C.e[i].nx) {
		int v = C.e[i].v;
		if (dfn[v] == 0) {
			Tarjan(v, i);
			low[u] = min(low[u], low[v]);
			if (low[v] > dfn[u]) // 注意这里
				cutbri[i] = cutbri[i ^ 1] = true;
		}
		else if (i != (fae ^ 1))
			low[u] = min(low[u], dfn[v]);
	}
	if (low[u] == dfn[u]) { // 注意这里区分点双
		++cnt;
		int x;
		do {
			x = stk.top(); stk.pop();
			bcc[cnt].pb(x);
			bccid[x] = cnt;
			++size[cnt];
		} while (x != u);
	}
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m;
	rep(i, 1, m) {
		int u, v;
		cin >> u >> v;
		C.AddEdge(u, v);
		C.AddEdge(v, u);
	}
	rep(i, 1, n) if (dfn[i] == 0) Tarjan(i, -1);
	cout << cnt << '\n';
	rep(i, 1, cnt) {
		cout << bcc[i].size() << ' ';
		for (auto j : bcc[i])
			cout << j << ' ';
		cout << '\n';
	}
	return 0;
}

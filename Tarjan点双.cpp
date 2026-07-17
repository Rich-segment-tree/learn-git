#include "headers/basic.h"
const int N = 5e5 + 10, M = 2e6 + 10;
ChainForwardStar<int> C, C1;
stack<int> stk;
int dfn[N], low[N], timestamp;
int cnt, sz[N];
bool cutv[N];
vector<int> dcc[N]; // dcc 中的成员
int dccid[N];
int n, m;
void Tarjan(int u, int fa) {
	dfn[u] = low[u] = ++timestamp;
	stk.push(u);
	int son = 0;
	for (int i = C.h[u]; i != -1; i = C.e[i].nx) {
		int v = C.e[i].v;
		if (v == fa) continue;
		if (dfn[v] == 0) {
			++son;
			Tarjan(v, u);
			low[u] = min(low[u], low[v]);
			if (low[v] >= dfn[u]) { // 注意这里区分边双
				if (fa != 0) cutv[u] = true;
				++cnt;
				dcc[cnt].pb(u); // 割点属于多个点双
				int x;
				do {
					x = stk.top(); stk.pop();
					++sz[cnt];
					dcc[cnt].pb(x);
				} while (x != v);
			}
		}
		else low[u] = min(low[u], dfn[v]);
	}
	if (fa == 0 && son == 0) dcc[++cnt].pb(u); // 判断独立点
	if (fa == 0 && son >= 2) cutv[u] = true;
}
int Main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m;
	rep(i, 1, m) {
		int u, v;
		cin >> u >> v;
		C.AddEdge(u, v);
		C.AddEdge(v, u);
	}
	rep(i, 1, n)
	if (dfn[i] == 0)
		Tarjan(i, 0);
	cout << cnt << '\n';
	rep(i, 1, cnt) {
		cout << dcc[i].size() << ' ';
		for (auto j : dcc[i])
			cout << j << ' ';
		cout << '\n';
	}
	int sum = cnt;
	for (int i = 1; i <= n; ++i)
		if (cutv[i])
			dccid[i] = ++sum; // 缩点后割点的新编号，相当于每个割点单独作为一个联通块
	for (int i = 1; i <= cnt; ++i) { // 建缩点后的图
		for (auto j : dcc[i]) {
			if (cutv[j]) {
				C1.AddEdge(i, dccid[j]);
				C1.AddEdge(dccid[j], i);
			}
			else dccid[j] = i;
		}
	}
	return 0;
}
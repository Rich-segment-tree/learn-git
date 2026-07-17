//ª·“È
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef unsigned int uint;
typedef string str;
#define mem(a,b) memset(a,b,sizeof(a))
#define debug(x) cerr<<#x<<'='<<x<<' '
#define int ll
//ifstream is("meeting.in",ios::in);
//ofstream os("meeting.out",ios::out);
//#define cin is
//#define cout os
const int N = 50010, M = N, INF = 1e18;
int n, siz[N];
struct Chain_Forward_Star {
	struct edge {
		int v, w, nxt;
	} e[M << 1];//±ﬂ
	int head[N], idx;
	Chain_Forward_Star(): idx(0) {
		memset(head, -1, sizeof(head));
	}
	void add_edge(int u, int v, int w = 1) {
		e[++idx] = edge{v, w, head[u]};
		head[u] = idx;
	}
} C;
int ans[N];
int ans1, sum = 1e18;
void dfs(int u, int depth, int f) {
	siz[u] = 1;
	ans[1] += depth;
	for (int i = C.head[u]; ~i; i = C.e[i].nxt) {
		int v = C.e[i].v;
		if (v == f) continue;
		dfs(v, depth + 1, u);
		siz[u] += siz[v];
	}
}
void dfs2(int u, int f) {
	if (u != 1)
		ans[u] = ans[f] + (n - siz[u]) - siz[u];
	if (sum > ans[u] || (sum == ans[u] && ans1 > u)) ans1 = u;
	sum = min(sum, ans[u]);
	for (int i = C.head[u]; ~i; i = C.e[i].nxt) {
		int v = C.e[i].v;
		if (v == f) continue;
		dfs2(v, u);
	}
}
signed main() {
	cin >> n;
	for (int i = 1, x, y; i < n; i++) {
		cin >> x >> y;
		C.add_edge(x, y);
		C.add_edge(y, x);
	}
	dfs(1, 0, 0);
	dfs2(1, 0);
	cout << ans1 << " " << sum;
	return 0;
}

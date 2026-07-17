//у╫бтсно╥
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef unsigned int uint;
typedef string str;
#define mem(a,b) memset(a,b,sizeof(a))
#define debug(x) cerr<<#x<<'='<<x<<' '
#define int ll
const int N = 1510;
int n;
template<int N, int M, typename t1 = int>
struct Chain_Forward_Star {
	struct edge {
		int v, nxt;
		t1 w;
	} e[M << 1];
	int head[N], idx;
	Chain_Forward_Star() {
		clear();
	}
	void clear() {
		memset(head, -1, sizeof(head));
		idx = 0;
	}
	void add_edge(int u, int v, t1 w = 1) {
		e[++idx] = edge{v, head[u], w};
		head[u] = idx;
	}
};
Chain_Forward_Star<N, N> C;
int dp[N][2];
void dfs(int u, int fa) {
	dp[u][0] = 0;
	dp[u][1] = 1;
	for (int i = C.head[u]; ~i; i = C.e[i].nxt) {
		int v = C.e[i].v;
		if (v == fa) continue;
		dfs(v, u);
		dp[u][0] += dp[v][1];
		dp[u][1] += min(dp[v][1], dp[v][0]);
	}
}
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin >> n;
	for (int i = 1; i <= n; i++) {
		int u, m;
		cin >> u >> m;
		for (int j = 1; j <= m; j++) {
			int v;
			cin >> v;
			C.add_edge(u, v);
			C.add_edge(v, u);
		}
	}
	dfs(0, -1);
	cout << min(dp[0][0], dp[0][1]);
	return 0;
}

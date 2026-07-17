//[USACO17DEC] Barn Painting G
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define mem(a,b) memset(a,b,sizeof(a))
#define debug(x) cerr<<#x<<'='<<x<<' '
#define int ll
const int N = 100010, M = N, MOD = 1000000007;
int n, k;
int dp[N][4];
int color[N];
struct Chain_Forward_Star { //链式前向星
	struct edge {
		int v, w, nxt;//终点,权值,下一条边的编号
	} e[M << 1];//边
	int head[N], idx;
	Chain_Forward_Star() {
		clear();
	}
	void clear() {
		memset(head, -1, sizeof(head));
		idx = 0;
	}
	void add_edge(int u, int v, int w = 1) { //加边
		e[++idx] = edge{v, w, head[u]};
		head[u] = idx;
	}
} C;
void dfs(int u, int f) {
	if (!color[u])
		dp[u][1] = dp[u][2] = dp[u][3] = 1;
	else
		dp[u][color[u]] = 1;
	for (int i = C.head[u]; ~i; i = C.e[i].nxt) {
		int v = C.e[i].v;
		if (v == f) continue;
		dfs(v, u);
		int sum = dp[v][1] + dp[v][2] + dp[v][3];
		if (!color[u]) {
			dp[u][1] *= (sum - dp[v][1]), dp[u][1] %= MOD;
			dp[u][2] *= (sum - dp[v][2]), dp[u][2] %= MOD;
			dp[u][3] *= (sum - dp[v][3]), dp[u][3] %= MOD;
		}
		else {
			dp[u][color[u]] *= (sum - dp[v][color[u]]);
			dp[u][color[u]] %= MOD;
		}
	}
}
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin >> n >> k;
	for (int i = 1, u, v; i < n; i++) {
		cin >> u >> v;
		C.add_edge(u, v);
		C.add_edge(v, u);
	}
	for (int i = 1, u, col; i <= k; i++) {
		cin >> u >> col;
		color[u] = col;
	}
	dfs(1, 0);
	cout << (dp[1][1] + dp[1][2] + dp[1][3]) % MOD;
	return 0;
}

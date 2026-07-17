//[CTSC1997] 选课
//#pragma GCC optimize("Ofast")
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef unsigned int uint;
typedef string str;
#define mem(a,b) memset(a,b,sizeof(a))
#define debug(x) cerr<<#x<<'='<<x<<' '
const int N = 310, M = N;
int n, m;
int w[N];
struct Chain_Forward_Star {
	struct edge {
		int v, w, nxt;
	} e[M << 1];//边
	int head[N], idx;
	Chain_Forward_Star() {
		clear();
	}
	void clear() {
		memset(head, -1, sizeof(head));
		idx = 0;
	}
	void add_edge(int u, int v, int w = 1) {
		e[++idx] = edge{v, w, head[u]};
		head[u] = idx;
	}
} C;
int dp[N][N];
void dfs(int u, int f) {
	for (int i = 1; i <= m; i++)
		dp[u][i] = w[u];//一定会选根节点
	for (int i = C.head[u]; ~i; i = C.e[i].nxt) {
		int v = C.e[i].v;
		if (v == f) continue;
		dfs(v, u);
		for (int i = m; i >= 1; i--) //给u子树分配i
			for (int j = 0; j <= i - 1; j++)//给v子树分配j,不超过i-1;
				dp[u][i] = max(dp[u][i], dp[v][j] + dp[u][i - j]);
	}
}
void solve() {
	m++;
	dfs(0, 0);
	cout << dp[0][m];
}
int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		int k;
		cin >> k >> w[i];
		C.add_edge(i, k);
		C.add_edge(k, i);
	}
	solve();
	return 0;
}

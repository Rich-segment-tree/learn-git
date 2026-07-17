//重建道路
//#pragma GCC optimize("Ofast")
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef unsigned int uint;
typedef string str;
#define mem(a,b) memset(a,b,sizeof(a))
#define debug(x) cerr<<#x<<'='<<x<<' '
const int N = 160, M = N;
int n, p;
vector<int> e[N];
int cnt[N], son[N];
int dp[N][N];
void dfs(int u) {
	cnt[u] = 1;
	if (!e[u].size()) {
		dp[u][1] = 0;
		cnt[u] = 1;
		return;
	}
	for (int i = 0; i < e[u].size(); i++) {
		int v = e[u][i];
		dfs(v);
		cnt[u] += cnt[v];
		for (int j = cnt[u]; j >= 0; j--) //保留p个节点
			for (int k = 1; k <= j - 1; k++) //给v子树保留j个节点
				dp[u][j] = min(dp[u][j], dp[v][k] + dp[u][j - k] - 1); //u到v的边不能删去
	}
}
void solve() {
	mem(dp, 0x3f);
	for (int i = 1; i <= n; i++)
		dp[i][1] = son[i];
	dfs(1);
	int ans = dp[1][p]; //根节点无父亲，不需要删除上游的那条边
	for (int i = 2; i <= n; i++)
		ans = min(ans, dp[i][p] + 1);
	cout << ans;
}
int main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin >> n >> p;
	for (int i = 1, u, v; i < n; i++) {
		cin >> u >> v;
		e[u].push_back(v);
		son[u]++;
	}
	solve();
	return 0;
}

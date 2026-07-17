#include <bits/stdc++.h>
#include <cstring>
using std::cin; using std::cout;
const int MAXN = 205;
std::vector<int> g[MAXN];
int n, m, t, ans, match[MAXN << 1];
bool ban[MAXN][MAXN], vis[MAXN << 1];
bool dfs(int u) {
	for (int v : g[u]) {
		if (vis[v]) continue;
		vis[v] = true;
		if (!match[v] || dfs(match[v])) {
			match[v] = u;
			return true;
		}
	}
	return false;
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m >> t;
	for (int i = 1, x, y; i <= t; i++)
		cin >> x >> y, ban[x][y] = true;
	for (int i = 1; i <= n; i++)
		for (int j = 1; j <= m; j++)
			if (!ban[i][j])
				g[i].push_back(j + n);
	for (int i = 1; i <= n; i++) {
		memset(vis, 0, sizeof vis);
		ans += dfs(i);
	}
	cout << ans;
	return 0;
}

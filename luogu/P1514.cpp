//引水入城
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(int i = (a); i >= (b); --i)
#define il inline
#define mem(a, b) memset(a, b, sizeof a)
#define debug(x) cerr << #x << '=' << x << ' '
#define FILE(x) freopen(x".in", "r", stdin)
#define int ll
const int N = 510;
int n, m, a[N][N];
int dx[] = {-1, 1, 0, 0};
int dy[] = {0, 0, -1, 1};
bool vis[N][N];
int l[N][N], r[N][N];
il void dfs(int x, int y) {
	vis[x][y] = true;
	rep(i, 0, 3) {
		int xx = x + dx[i], yy = y + dy[i];
		if (xx < 1 || xx > n || yy < 1 || yy > m || a[xx][yy] >= a[x][y]) continue;
		if (!vis[xx][yy]) dfs(xx, yy);
		l[x][y] = min(l[x][y], l[xx][yy]);
		r[x][y] = max(r[x][y], r[xx][yy]);
	}
}
int ans1 = 1, ans2;

signed main() {
	//	FILE("flow");
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	cin >> n >> m;
	rep(i, 1, n) rep(j, 1, m) cin >> a[i][j];
	mem(l, 0x3f);
	mem(r, 0);
	rep(j, 1, m) l[n][j] = r[n][j] = j;
	rep(j, 1, m) if (!vis[1][j]) dfs(1, j);
	rep(j, 1, m)
	if (!vis[n][j])
		ans1 = 0, ++ans2;
	if (ans1 == 0)
		return cout << ans1 << '\n' << ans2, 0;
	//	rep(i, 1, m) cout << l[n][i] << ' ' << r[n][i] << '\n';
	int left = 1;
	while (left <= m) {
		int maxr = 0;
		rep(i, 1, m)
		if (l[1][i] <= left)
			maxr = max(maxr, r[1][i]);
		++ans2;
		left = maxr + 1;
	}
	cout << ans1 << '\n' << ans2;
	return 0;
}
/*
2 5
1 1 1 1 1
2 2 2 2 2
*/

//ÂíµÄ±éÀú
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define rep(i, a, b) for(re int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(re int i = (a); i >= (b); --i)
#define il inline
#define re register
#define mem(a,b) memset(a, b, sizeof a)
#define debug(x) cerr << #x << '=' << x << ' '
//#define int ll
//#define double ldb
const int N = 410, M = N;
int n, m, x, y;
int dis[N][N], vis[N][N];
int dx[] = {1, 1, -1, -1, 2, 2, -2, -2};
int dy[] = {2, -2, 2, -2, 1, -1, 1, -1};
struct node {
	int x, y;
};
il void bfs(int a, int b) {
	mem(dis, -1);
	dis[a][b] = 0;
	queue<node> q;
	q.push({a, b});
	while (!q.empty()) {
		int x = q.front().x, y = q.front().y;
		q.pop();
		if (vis[x][y]) continue;
		vis[x][y] = true;
		rep(i, 0, 7) {
			int xx = x + dx[i], yy = y + dy[i];
			if (xx < 1 || xx > n || yy < 1 || yy > m) continue;
			if (!vis[xx][yy]) {
				dis[xx][yy] = dis[x][y] + 1;
				q.push({xx, yy});
			}
		}
	}
}
int main() {
	cin >> n >> m >> x >> y;
	bfs(x, y);
	rep(i, 1, n) {
		rep(j, 1, m)
		cout << left << setw(5) << dis[i][j];
		cout << '\n';
	}
	return 0;
}

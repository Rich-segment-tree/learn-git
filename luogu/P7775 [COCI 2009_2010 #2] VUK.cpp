#include <bits/stdc++.h>
#define rep(i, a, b) for (auto i = (a), _end_ = (b); (i <= _end_); ++i)
#define per(i, a, b) for (auto i = (a), _end_ = (b); (i >= _end_); --i)
using std::cin; using std::cout;
using ll = long long;
const int MAXN = 505;
int n, m;
int sx, sy, tx, ty;
int Dis(int i, int j, int k, int l) { return abs(i - k) + abs(j - l); }
int dis[MAXN][MAXN];
int dx[] = {-1, 1, 0, 0};
int dy[] = {0, 0, -1, 1};
std::queue<std::pair<int, int> > q;
void Bfs() {
	while (!q.empty()) {
		int x = q.front().first, y = q.front().second;
		q.pop();
		for (int k = 0; k < 4; ++k) {
			int xx = x + dx[k], yy = y + dy[k];
			if (xx < 1 || xx > n || yy < 1 || yy > m) continue;
			if (dis[xx][yy] > dis[x][y] + 1) {
				dis[xx][yy] = dis[x][y] + 1;
				q.push({xx, yy});
			}
		}
	}
}
int Id(int i, int j) { return (i - 1) * m + j; }
int fa[MAXN * MAXN];
int Find(int x) {  return (fa[x] == x ? x : fa[x] = Find(fa[x])); }
void Merge(int x, int y) { x = Find(x), y = Find(y); fa[y] = x; }
bool Check(int lim) {
	rep (i, 1, n * m) fa[i] = i;
	rep (i, 1, n) {
		rep (j, 1, m) {
			if (dis[i][j] < lim) continue;
			for (int k = 0; k < 4; ++k) {
				int x = i + dx[k], y = j + dy[k];
				if (x < 1 || x > n || y < 1 || y > m || dis[x][y] < lim) continue;
				Merge(Id(i, j), Id(x, y));
			}
		}
	}
	return Find(Id(sx, sy)) == Find(Id(tx, ty));
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m;
	memset(dis, 0x3f, sizeof dis);
	rep (i, 1, n) {
		rep (j, 1, m) {
			char ch;
			cin >> ch;
			if (ch == 'V') sx = i, sy = j;
			if (ch == 'J') tx = i, ty = j;
			if (ch == '+') { q.push({i, j}); dis[i][j] = 0; }
		}
	}
	Bfs();
	int l = 0, r = 2000, ans;
	while (l <= r) {
		int mid = (l + r) >> 1;
		if (Check(mid)) {
			ans = mid;
			l = mid + 1;
		}
		else r = mid - 1;
	}
	cout << ans;
	return 0;
}
// [TJOI2013] 攻击装置
#include <bits/stdc++.h>
using std::cin; using std::cout;
const int MAXN = 205, inf = 0x3f3f3f3f;
const int MAXP = MAXN * MAXN;
const int MAXE = MAXP * 100;
int n;
int Id(int i, int j) { return (i - 1) * n + j; }
bool lim[MAXN][MAXN]; int sum;

struct Edge {
	int v, nx, cap;
} e[MAXE];
int h[MAXP], idx;
void AddEdge(int u, int v, int w) {
	e[idx] = {v, h[u], w}, h[u] = idx++;
	e[idx] = {u, h[v], 0}, h[v] = idx++;
}
int dx[] = {-1, -2, 1, 2, -1, -2, 1, 2};
int dy[] = {-2, -1, -2, -1, 2, 1, 2, 1};
int s, t;

int dep[MAXP];
bool Bfs() {
	memset(dep, 0, sizeof dep);
	std::queue<int> q; q.push(s); dep[s] = 1;
	while (!q.empty()) {
		int u = q.front(); q.pop();
		for (int i = h[u]; ~i; i = e[i].nx) {
			int v = e[i].v;
			if (!dep[v] && e[i].cap) {
				dep[v] = dep[u] + 1;
				q.push(v);
			}
		}
	}
	return dep[t] != 0;
}
int lst[MAXP];
int Dfs(int u, int flow) {
	if (u == t || !flow) return flow;
	int res = 0;
	for (int &i = lst[u]; ~i; i = e[i].nx) {
		int v = e[i].v;
		if (dep[v] == dep[u] + 1 && e[i].cap) {
			int x = Dfs(v, std::min(e[i].cap, flow));
			if (!x) continue;
			e[i].cap -= x; e[i ^ 1].cap += x;
			res += x; flow -= x;
			if (!flow) break;
		}
	}
	return res;
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	memset(h, -1, sizeof h);
	cin >> n;
	s = 0, t = n * n + 1;
	for (int i = 1; i <= n; ++i) {
		for (int j = 1; j <= n; ++j) {
			char ch; cin >> ch;
			if (ch == '1') lim[i][j] = 1, ++sum;
		}
	}
	for (int i = 1; i <= n; ++i) {
		for (int j = 1; j <= n; ++j) {
			if (lim[i][j]) continue;
			if ((i + j) % 2) {
				AddEdge(s, Id(i, j), 1);
				for (int k = 0; k < 8; ++k) {
					int x = i + dx[k], y = j + dy[k];
					if (x < 1 || x > n || y < 1 || y > n || lim[x][y]) continue;
					AddEdge(Id(i, j), Id(x, y), inf);
				}
			}
			else AddEdge(Id(i, j), t, 1);
		}
	}
	int ans = n * n - sum;
	while (Bfs()) {
		memcpy(lst, h, sizeof h);
		ans -= Dfs(s, inf);
	}
	cout << ans;
	return 0;
}

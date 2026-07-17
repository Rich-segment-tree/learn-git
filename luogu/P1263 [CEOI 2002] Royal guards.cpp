#include <bits/stdc++.h>
using std::cin; using std::cout;
using ll = long long;

const int MAXN = 205;
const int MAXP = MAXN * MAXN, MAXE = (MAXN * 2 + MAXN * MAXN) * 2;
struct Chain {
	struct Edge {
		int v, nx, cap;
	} e[MAXE];
	int h[MAXP], idx;
	Chain() { memset(h, -1, sizeof h), idx = 0; }
	void AddEdge(int u, int v, int w) {
		e[idx] = {v, h[u], w}, h[u] = idx++;
		e[idx] = {u, h[v], 0}, h[v] = idx++;
	}
} C;
int n, m;
int g[MAXN][MAXN];
int r[MAXN][MAXN], c[MAXN][MAXN]; 
int cntr, cntc;
int s, t;

int dep[MAXP];
bool Bfs() {
	memset(dep, 0, sizeof dep);
	std::queue<int> q; q.push(s); dep[s] = 1;
	while (!q.empty()) {
		int u = q.front(); q.pop();
		for (int i = C.h[u]; ~i; i = C.e[i].nx) {
			int &v = C.e[i].v, &cap = C.e[i].cap;
			if (cap && !dep[v]) {
				dep[v] = dep[u] + 1;
				if (v == t) return true;
				q.push(v);
			}
		}
	}
	return false;
}
int lst[MAXP];
int Dfs(int u, int flow) {
	if (u == t || !flow) return flow;
	int res = 0;
	for (int &i = lst[u]; ~i; i = C.e[i].nx) {
		int &v = C.e[i].v, &cap = C.e[i].cap;
		if (cap && dep[v] == dep[u] + 1) {
			int x = Dfs(v, std::min(cap, flow));
			if (x) {
				cap -= x; C.e[i ^ 1].cap += x;
				res += x; flow -= x;
				if (!flow) break;
			}
		}
	}
	return res;
}

bool guard[MAXN][MAXN];
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m;
	for (int i = 1; i <= n; ++i) {
		for (int j = 1; j <= m; ++j) {
			cin >> g[i][j];
		}
	}
	for (int i = 1; i <= n; ++i) {
		for (int j = 1; j <= m; ++j) {
			if (g[i][j] == 2) continue;
			if (j == 1 || g[i][j - 1] == 2) ++cntr;
			r[i][j] = cntr;
		}
	}
	for (int j = 1; j <= m; ++j) {
		for (int i = 1; i <= n; ++i) {
			if (g[i][j] == 2) continue;
			if (i == 1 || g[i - 1][j] == 2) ++cntc;
			c[i][j] = cntc;
		}
	}
	s = cntr + cntc + 1, t = s + 1;
	for (int i = 1; i <= cntr; ++i) C.AddEdge(s, i, 1);
	for (int i = 1; i <= cntc; ++i) C.AddEdge(cntr + i, t, 1);
	for (int i = 1; i <= n; ++i) {
		for (int j = 1; j <= m; ++j) {
			if (g[i][j] != 0) continue;
			C.AddEdge(r[i][j], cntr + c[i][j], 1);
		}
	}
	int ans = 0;
	while (Bfs()) {
		for (int i = 1; i <= t; ++i) lst[i] = C.h[i];
		ans += Dfs(s, 0x3f3f3f3f);
	}
	cout << ans << '\n';
    for (int i = 1; i <= cntr; ++i) {
        for (int j = C.h[i]; ~j; j = C.e[j].nx) {
            int v = C.e[j].v;
            if (v != s && C.e[j].cap == 0) {
				bool flag = 0;
                for (int x = 1; x <= n; ++x) {
                    for (int y = 1; y <= m; ++y) {
                        if (r[x][y] == i && c[x][y] == v - cntr && g[x][y] == 0) {
                            cout << x << ' ' << y << '\n';
							flag = 1;
							break;
                        }
                    }
					if (flag) break;
                }
            }
        }
    }
	return 0;
}

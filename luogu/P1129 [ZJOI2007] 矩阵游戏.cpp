#include <bits/stdc++.h>
#define rep(i, a, b) for (auto i = (a), _end_ = (b); (i <= _end_); ++i)
#define per(i, a, b) for (auto i = (a), _end_ = (b); (i >= _end_); --i)
using std::cin; using std::cout;
using ll = long long;
const int MAXN = 405, MAXM = (MAXN * 2 + MAXN * MAXN) * 2;
const int inf = 0x3f3f3f3f;
int n;
struct ChainForwardStar {
	struct Edge {
		int v, cap, nx; 
	} e[MAXM];
	int h[MAXN], idx;
	ChainForwardStar() { Clear(); }
	void Clear() { memset(h, -1, sizeof h); idx = 0; }
	void AddEdge(int u, int v, int w) {
		e[idx] = {v, w, h[u]}; h[u] = idx++;
		e[idx] = {u, 0, h[v]}; h[v] = idx++;
	}
} C;
int s, t;
int dep[MAXN];
bool Bfs() {
	memset(dep, 0, sizeof dep);
	std::queue<int> q; q.push(s); dep[s] = 1;
	while (!q.empty()) {
		int u = q.front(); q.pop();
		for (int i = C.h[u]; ~i; i = C.e[i].nx) {
			int v = C.e[i].v, cap = C.e[i].cap;
			if (!dep[v] && cap) {
				dep[v] = dep[u] + 1;
				if (v == t) return true;
				q.push(v);
			}
		}
	}
	return false;
}
int lst[MAXN];
int Dfs(int u, int flow) {
	if (u == t || !flow) return flow;
	int res = 0;
	for (int &i = lst[u]; ~i; i = C.e[i].nx) {
		int v = C.e[i].v, cap = C.e[i].cap;
		if (dep[v] == dep[u] + 1 && cap) {
			int x = Dfs(v, std::min(cap, flow));
			if (x) {
				C.e[i].cap -= x; C.e[i ^ 1].cap += x;
				res += x; flow -= x;
				if (!flow) break;
			}
		}
	}
	if (!res) dep[u] = 0;
	return res;
}
void Solve() {
	cin >> n;
	s = 2 * n + 1, t = s + 1;
	for (int i = 1; i <= n; ++i) C.AddEdge(s, i, 1), C.AddEdge(i + n, t, 1);
	for (int i = 1; i <= n; ++i) {
		for (int j = 1; j <= n; ++j) {
			int x; cin >> x;
			if (x == 1) C.AddEdge(i, j + n, inf);
		}
	}
	int ans = 0;
	while (Bfs()) {
		memcpy(lst, C.h, sizeof lst);
		ans += Dfs(s, inf);
	}
	if (ans >= n) cout << "Yes\n";
	else cout << "No\n";
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	int t; cin >> t;
	for (; t--; ) {
		Solve();
		C.Clear();
	}
	return 0;
}

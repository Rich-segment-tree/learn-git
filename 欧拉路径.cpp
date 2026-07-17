#include <bits/stdc++.h>
using ll = long long;
using std::cin; using std::cout;
using std::max; using std::min; using std::swap;

const int MAXN = 1e5 + 10, MAXM = 2e5 + 10;
int n, m;
int in[MAXN];
std::vector<int> g[MAXN];
int hd[MAXN];
std::stack<int> s;
void Dfs(int u) {
	for (int &i = hd[u]; i < (int)g[u].size();)
		Dfs(g[u][i++]);
	s.push(u);
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m;
	for (int i = 1; i <= m; ++i) {
		int u, v; cin >> u >> v;
		g[u].emplace_back(v); ++in[v];
	}
	int st = 0;
	for (int u = 1; u <= n; ++u) {
		auto &v = g[u];
		std::sort(v.begin(), v.end());
		if (abs((int)v.size() - in[u]) > 1)
			return cout << "No", 0;
		if ((int)v.size() > in[u]) {
			if (st) return cout << "No", 0;
			else st = u;
		}
	}
	Dfs(st ? st : 1);
	if ((int)s.size() != m + 1) // 没有走全每条边
		return cout << "No", 0;
	while (!s.empty()) {
		cout << s.top() << ' '; s.pop();
	}
	return 0;
}

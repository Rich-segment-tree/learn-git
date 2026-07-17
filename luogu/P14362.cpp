#include <bits/stdc++.h>
using ll = long long;
using std::cin;
using std::cout;
using std::min;
using std::max;
using std::swap;

const int MAXN = 1e4 + 5, MAXM = 1e6 + 5, MAXK = 11;
int n, m, k;
int c[MAXK], a[MAXK][MAXN];
struct UnionFind {
	int fa[MAXN + MAXK], siz[MAXN + MAXK];
	void Clear(int n) {
		for (int i = 1; i <= n; ++i) fa[i] = i, siz[i] = 1;
	}
	int Find(int x) { return x == fa[x] ? x : fa[x] = Find(fa[x]); }
	bool Merge(int x, int y) {
		if (x == y) return false;
		x = Find(x), y = Find(y);
		if (x == y) return false;
		if (siz[y] > siz[x]) swap(x, y);
		fa[y] = x;
		siz[x] += siz[y];
		return true;
	}
};
struct Edge {
	int u, v;
	ll w;
	bool canuse;
	bool operator < (const Edge &oth) const {
		return w < oth.w;
	}
} e[MAXM];
int cnt;
ll ans;
int maxdis;
UnionFind U;
ll Kruskal1() {
	U.Clear(n);
	ll res = 0;
	int tot = 0;
	for (int i = 1; i <= m; ++i) {
		int u = e[i].u, v = e[i].v; ll w = e[i].w;
		if (U.Merge(u, v)) {
			++tot;
			res += w;
			e[++cnt] = e[i];
			if (tot == n - 1) {
				maxdis = w;
				break;
			}
		}
	}
	return res;
}
ll Kruskal2(int n) {
	U.Clear(::n + k);
	ll res = 0;
	int tot = 0;
	for (int i = 1; i <= cnt; ++i) {
		if (!e[i].canuse) continue;
		int u = e[i].u, v = e[i].v; ll w = e[i].w;
		if (U.Merge(u, v)) {
			++tot;
			res += w;
			if (tot == n - 1) break;
		}
	}
	return res;
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	//	freopen("road3.in", "r", stdin); // 5182974424
	cin >> n >> m >> k;
	for (int i = 1; i <= m; ++i) {
		cin >> e[i].u >> e[i].v >> e[i].w;
		e[i].canuse = 1;
	}
	std::sort(e + 1, e + m + 1);
	ans = Kruskal1();
	if (k == 0) { cout << ans; return 0; }
	for (int i = 1; i <= k; ++i) {
		cin >> c[i];
		for (int j = 1; j <= n; ++j) {
			cin >> a[i][j];
			if (a[i][j] < maxdis)
				e[++cnt] = {n + i, j, a[i][j], 0};
		}
	}
	std::sort(e + 1, e + cnt + 1);
	for (int s = 1; s < (1 << k); ++s) {
		int tot = 0;
		ll res = 0;
		for (int i = 1; i <= k; ++i) {
			if (s & (1 << (i - 1))) {
				res += c[i];
				++tot;
				for (int j = 1; j <= cnt; ++j)
					if (e[j].u == n + i || e[j].v == n + i)
						e[j].canuse = 1;
			}
		}
		ll tmp = Kruskal2(n + tot) + res;
		ans = min(ans, tmp);
		for (int i = 1; i <= k; ++i) {
			if (s & (1 << (i - 1))) {
				for (int j = 1; j <= cnt; ++j)
					if (e[j].u == n + i || e[j].v == n + i)
						e[j].canuse = 0;
			}
		}
	}
	cout << ans;
	return 0;
}

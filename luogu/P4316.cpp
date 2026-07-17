//ÂÌ¶¹ÍÜµÄ¹éËŞ
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef long double ldb;
#define mem(a,b) memset(a, b, sizeof(a))
#define debug(x) cerr << #x << '=' << x << ' '
#define int ll
#define double ldb
const int N = 1e5 + 10, M = (N << 1);
int n, m;
class Chain_Forward_Star {
  public:
	struct edge {
		int v, w, nxt;
	} e[M];
	int head[N], idx;
	Chain_Forward_Star() {clear();}
	void clear() {idx = 0, memset(head, -1, sizeof head);}
	void add_edge(const int u, const int v, const int w = 1) {//¼Ó±ß
		e[++idx] = {v, w, head[u]};
		head[u] = idx;
	}
};
Chain_Forward_Star C;
int out[N];
double ans = 0;
void dfs(int u, int f, double mul, double dis) {
	if (u == n) {
		ans += dis / (1.0 * mul);
		return;
	}
	for (int i = C.head[u]; i != -1; i = C.e[i].nxt)
		if (C.e[i].v != f)
			dfs(C.e[i].v, u, mul * out[u], dis + C.e[i].w);
}
signed main() {
	//	freopen("home.in", "r", stdin);
	//	freopen("home.out", "w", stdout);
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> n >> m;
	for (int i = 1, u, v, w; i <= m; ++i) {
		cin >> u >> v >> w;
		C.add_edge(u, v, w);
		++out[u];
	}
	dfs(1, -1, 1.0, 0.0);
	cout << fixed << setprecision(2) << ans;
	return 0;
}

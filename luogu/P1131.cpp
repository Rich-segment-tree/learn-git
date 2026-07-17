//Ê±Ì¬Í¬²½
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(int i = (a); i >= (b); --i)
#define il inline
#define mem(a,b) memset(a, b, sizeof a)
#define debug(x) cerr << #x << '=' << x << ' '
#define int ll
const int N = 5e5 + 10;
int s, n;
template<typename T, const int N, const int M, const int flag>
class chain_forward_star {
  public:
	struct edge {
		int v, nxt;
		T w;
	} e[M * flag];
	int head[N], idx;
	chain_forward_star() {
		clear();
	}
	il void clear() {
		mem(head, -1), idx = 0;
	}
	il void add_edge(const int u, const int v, const T w = 1) {
		e[++idx] = {v, head[u], w};
		head[u] = idx;
	}
};
chain_forward_star<int, N, N, 2> c;
int dis[N];
bool leaf[N];
int maxn, ans;
il void dfs(int u, int f) {
	for (int i = c.head[u]; i != -1; i = c.e[i].nxt) {
		int v = c.e[i].v, w = c.e[i].w;
		if (v == f) continue;
		dfs(v, u);
		dis[u] = max(dis[u], dis[v] + w);
	}
	for (int i = c.head[u]; i != -1; i = c.e[i].nxt) {
		int v = c.e[i].v, w = c.e[i].w;
		if (v == f) continue;
		ans += dis[u] - dis[v] - w;
	}
}
signed main() {
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	cin >> n >> s;
	rep(i, 2, n) {
		int a, b, t;
		cin >> a >> b >> t;
		c.add_edge(a, b, t);
		c.add_edge(b, a, t);
	}
	dis[s] = 0;
	dfs(s, 0);
	cout << ans;
	return 0;
}

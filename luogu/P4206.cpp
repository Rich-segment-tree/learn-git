//[NOI2005] 聪聪与可可
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef long double ldb;
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(int i = (a); i >= (b); --i)
#define il inline
#define double ldb
#define mem(a,b) memset(a, b, sizeof(a))
#define debug(x) cerr << #x << '=' << x << ' '
#define int ll
const int N = 1010, M = 1010, INF = 0x3f3f3f3f3f3f3f3f;
int n, m, s, t;
int du[N];
double dp[N][N];//猫在点i, 老鼠在点j, 猫抓到老鼠的期望步数
int nxt[N][N];//猫在点i, 老鼠在点j, 猫的下一个走位为nxt[i][j]
template<typename T> class chain_forward_star {
  public:
	struct node {
		int v, nxt;
		T w;
	} e[M << 1];
	int head[N], idx;
	chain_forward_star() {
		clear();
	}
	il void clear() {
		mem(head, -1);
		idx = 0;
	}
	il void add_edge(int u, int v, T w = 1) {
		e[++idx] = {v, head[u], w};
		head[u] = idx;
	}
};
chain_forward_star<int> c;
int dis[N][N];
bool visi[N][N];
struct node {
	int name, dis;
	bool operator < (const node &x) const {
		return x.dis < dis;
	}
};
void dijkstra(int s) {
	dis[s][s] = 0;
	priority_queue<node> pq;
	pq.push({s, 0});
	while (!pq.empty()) {
		node tmp = pq.top();
		pq.pop();
		int u = tmp.name;
		if (visi[s][u]) continue;
		visi[s][u] = true;
		for (int i = c.head[u]; i != -1; i = c.e[i].nxt) {
			int v = c.e[i].v, w = c.e[i].w;
			if (dis[s][u] + w < dis[s][v]) {
				dis[s][v] = dis[s][u] + w;
				if (!visi[s][v]) pq.push({v, dis[s][v]});
			}
		}
	}
}
bool vis[N][N];
double dfs(int u, int v) {
	if (vis[u][v]) return dp[u][v];
	if (u == v) return 0; //猫和老鼠同点
	int fir = nxt[u][v];
	int sec = nxt[fir][v];
	if (fir == v || sec == v) return 1; //如果猫走一步或两步可以到达
	dp[u][v] = 1;
	for (int h = c.head[v]; h != -1; h = c.e[h].nxt) {
		int w = c.e[h].v;
		dp[u][v] += dfs(sec, w) / (du[v] + 1);
	}
	dp[u][v] += dfs(sec, v) / (du[v] + 1);
	vis[u][v] = true;
	return dp[u][v];
}
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> n >> m >> s >> t;
	rep(i, 1, m) {
		int x, y;
		cin >> x >> y;
		c.add_edge(x, y);
		c.add_edge(y, x);
		++du[x], ++du[y];
	}
	rep(i, 1, n) rep(j, 1, n)
	dis[i][j] = nxt[i][j] = INF;
	rep(i, 1, n) dijkstra(i);
	rep(i, 1, n)
	for (int h = c.head[i]; h != -1; h = c.e[h].nxt) {
		int v = c.e[h].v;
		rep(j, 1, n)
		if (dis[i][j] - 1 == dis[v][j])
			nxt[i][j] = min(nxt[i][j], v);
		//猫必须走到离老鼠最近的点，如距离有相同，则选编号最小的点
	}
	cout << fixed << setprecision(3) << dfs(s, t);
	return 0;
}

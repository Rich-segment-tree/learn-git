//Ñ°ÕÒµÀÂ·
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(int i = (a); i >= (b); --i)
#define il inline
#define mem(a, b) memset(a, b, sizeof a)
#define debug(x) cerr << #x << '=' << x << ' '
#define FILE(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
#define int ll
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
	il void add_edge(const int u, const int v, const T w = 1) {//¼Ó±ß
		e[++idx] = {v, head[u], w};
		head[u] = idx;
	}
};
const int N = 1e4 + 10, M = 2e5 + 10;
int n, m, s, t;
bool liantong[N], can[N];
chain_forward_star<int, N, M, 1> c, c1;
il void bfs(int st) {
	queue<int> q;
	q.push(st);
	liantong[st] = true;
	while (!q.empty()) {
		int u = q.front();
		q.pop();
		for (int i = c1.head[u]; i != -1; i = c1.e[i].nxt) {
			int v = c1.e[i].v;
			if (!liantong[v]) {
				liantong[v] = true;
				q.push(v);
			}
		}
	}
}
int dis[N];
bool vis[N];
struct node {
	int name, dis;
	il bool operator < (const node &x) const {
		return x.dis < dis;
	}
};
il void dijkstra(int st) {
	mem(dis, 0x3f);
	dis[st] = 0;
	priority_queue<node> pq;
	pq.push({st, 0});
	while (!pq.empty()) {
		int u = pq.top().name;
		pq.pop();
		if (vis[u] || (!can[u])) continue;
		vis[u] = true;
		for (int i = c.head[u]; i != -1; i = c.e[i].nxt) {
			int v = c.e[i].v;
			if (!can[v]) continue;
			if (dis[v] > dis[u] + 1) {
				dis[v] = dis[u] + 1;
				pq.push({v, dis[v]});
			}
		}
	}
}
signed main() {
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	cin >> n >> m;
	rep(i, 1, m) {
		int x, y;
		cin >> x >> y;
		if (x == y) continue;
		c.add_edge(x, y);
		c1.add_edge(y, x);
	}
	cin >> s >> t;
	bfs(t);
	rep(u, 1, n) {
		bool flag = true;
		for (int i = c.head[u]; i != -1; i = c.e[i].nxt) {
			int v = c.e[i].v;
			if (!liantong[v]) {
				can[v] = false;
				flag = false;
				break;
			}
		}
		if (!flag) continue;
		can[u] = true;
	}
	dijkstra(s);
	cout << (dis[t] == 4557430888798830399 ? -1 : dis[t]);
	return 0;
}

// [CSP-J2019] 加工零件
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pii = pair<int, int>;
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(int i = (a); i >= (b); --i)
#define il inline
#define mem(a, b) memset(a, b, sizeof a)
#define debug(x) cerr << #x << '=' << x << ' '
const int N = 2e5 + 10;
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
	il void add_edge(const int u, const int v, const T w = 1) {//加边
		e[++idx] = {v, head[u], w};
		head[u] = idx;
	}
};
chain_forward_star<int, N, N, 5> c;
int n, m, q;
bool vis[N];
int dis[N];
struct node {
	int name, dis;
	il bool operator < (const node &x) const {
		return x.dis < dis;
	}
};
il void dijkstra(int s) {
	mem(dis, 0x3f);
	mem(vis, 0);
	priority_queue<node> pq;
	dis[s] = 0;
	pq.push({s, 0});
	while (!pq.empty()) {
		int u = pq.top().name;
		pq.pop();
		if (vis[u]) continue;
		vis[u] = true;
		for (int i = c.head[u]; i != -1; i = c.e[i].nxt) {
			int v = c.e[i].v, w = c.e[i].w;
			if (dis[v] > dis[u] + w) {
				dis[v] = dis[u] + w;
				pq.push({v, dis[v]});
			}
		}
	}
}
int main() {
	ios::sync_with_stdio(false);
	cin.tie(0), cout.tie(0);
	cin >> n >> m >> q;
	rep(i, 1, m) {
		int a, b;
		cin >> a >> b;
		c.add_edge(a, b + n);
		c.add_edge(a + n, b);
		c.add_edge(b + n, a);
		c.add_edge(b, a + n);
	}
	dijkstra(1);
	while (q--) {
		int a, b;
		cin >> a >> b;
		if (b & 1)
			cout << (dis[a + n] <= b ? "Yes\n" : "No\n");
		else cout << (dis[a] <= b ? "Yes\n" : "No\n");
	}
	return 0;
}

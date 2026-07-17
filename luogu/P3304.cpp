//[SDOI2013] 直径
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef unsigned int uint;
typedef string str;
#define mem(a,b) memset(a,b,sizeof(a))
#define debug(x) cerr<<#x<<'='<<x<<' '
#define int ll
const int N = 200010, M = N;
int n;
struct Chain_Forward_Star { //链式前向星
	struct edge {
		int v, w, nxt;//终点,权值,下一条边的编号
	} e[M << 1];//边
	int head[N], idx;
	Chain_Forward_Star() {
		clear();
	}
	void clear() {
		memset(head, -1, sizeof(head));
		idx = 0;
	}
	void add_edge(int u, int v, int w = 1) { //加边
		e[++idx] = edge{v, w, head[u]};
		head[u] = idx;
	}
} C;
int fa[N];
int dis[N];//到u点的距离
bool vis[N];
int max_dis;
int p;//最远点储存在p
void dfs(int u, int f) {
	fa[u] = f;
	for (int i = C.head[u]; ~i; i = C.e[i].nxt) {
		int v = C.e[i].v, w = C.e[i].w;
		if (v == f) continue;
		dis[v] = dis[u] + w;
		if (dis[v] > max_dis) {
			max_dis = dis[v];
			p = v;
		}
		dfs(v, u);
	}
}
void dfs2(int u, int f) {
	for (int i = C.head[u]; ~i; i = C.e[i].nxt) {
		int v = C.e[i].v, w = C.e[i].w;
		if (vis[v] || f == v) continue;
		dis[v] = dis[u] + w;
		max_dis = max(max_dis, dis[v]);
		dfs(v, u);
	}
}
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin >> n;
	for (int i = 1; i < n; i++) {
		int a, b, c;
		cin >> a >> b >> c;
		C.add_edge(a, b, c);
		C.add_edge(b, a, c);
	}
	dfs(1, 0);
	int x = p;
	max_dis = 0;
	dis[p] = 0;
	dfs(x, 0);
	int y = p;
	cout << max_dis << '\n';
	bool f = 0;
	for (int i = y; i; i = fa[i])
		vis[i] = 1;
	int xx = x, yy = y;
	for (int i = fa[yy]; i != xx; i = fa[i]) {
		int l_dis = dis[i], r_dis = dis[yy] - dis[i];
		dis[i] = max_dis = 0;
		dfs2(i, 0);//从i开始找最大距离
		if (max_dis == r_dis) y = i;
		if (max_dis == l_dis && !f) {
			f = 1;
			x = i;
		}
	}
	int ans = 1; //为什么初始化ans = 1 因为后面 (i != l) 没有把l算进去
	for (int i = fa[y]; i != x; i = fa[i])
		ans++;
	cout << ans;
	return 0;
}

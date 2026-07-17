//
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef unsigned int uint;
typedef double db;
typedef long double ldb;
typedef string str;
#define mem(a,b) memset(a,b,sizeof(a))
#define debug(x) cerr<<#x<<'='<<x<<''
#define int ll
//#define double ldb
const int N = 100010, M = N, MAXN = 1e8 + 10;
int n, m;
int sum, root;
int dis[N];
int ask[1010], ans[1010];
int dp[N], pd[MAXN], siz[N];
int sta[N], top;
int q[N];
int vis[N];
struct Chain_Forward_Star {
	struct edge {
		int v, w, nxt;
	} e[M << 1];
	int head[N], idx;
	Chain_Forward_Star() {
		clear();
	}
	void clear() {
		memset(head, -1, sizeof(head));
		idx = 0;
	}
	void add_edge(int u, int v, int w = 1) {
		e[++idx] = edge{v, w, head[u]};
		head[u] = idx;
	}
} C;
void get_focus(int u, int f) { //ÇóÖØÐÄ
	dp[u] = 0, siz[u] = 1;
	for (int i = C.head[u]; ~i; i = C.e[i].nxt) {
		int v = C.e[i].v;
		if (v == f || vis[v])continue;
		get_focus(v, u);
		siz[u] += siz[v];
		dp[u] = max(dp[u], siz[v]);
	}
	dp[u] = max(dp[u], sum - siz[u]);
	if (dp[u] < dp[root]) root = u;
}
void get_dis(int u, int f) {
	sta[++top] = dis[u];
	for (int i = C.head[u]; ~i; i = C.e[i].nxt) {
		int v = C.e[i].v, w = C.e[i].w;
		if (v == f || vis[v]) continue;
		dis[v] = dis[u] + w;
		get_dis(v, u);
	}
}
void calc(int u) {
	int c = 0;
	for (int i = C.head[u]; ~i; i = C.e[i].nxt) {
		int v = C.e[i].v, w = C.e[i].w;
		if (vis[v]) continue;
		top = 0, dis[v] = w, get_dis(v, u);
		for (int j = top ; j >= 1; j--)
			for (int k = 1; k <= m; k++) {
				if (ask[k] >= sta[j])
					ans[k] |= pd[ask[k] - sta[j]];
			}
		for (int j = top ; j >= 1; j--)
			q[++c] = sta[j], pd[sta[j]] = 1;
	}
	for (int i = 1; i <= c; i++)
		pd[q[i]] = 0;
}
void solve(int u) {
	vis[u] = pd[0] = 1;
	calc(u);
	for (int i = C.head[u]; ~i; i = C.e[i].nxt) {
		int v = C.e[i].v;
		if (vis[v]) continue;
		dp[0] = 0x3f3f3f3f, sum = siz[v], root = 0;
		get_focus(v, 0), solve(root);
	}
}
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin >> n >> m;
	dp[0] = sum = n;
	for (int i = 1, u, v, w; i < n; i++) {
		cin >> u >> v >> w;
		C.add_edge(u, v, w);
		C.add_edge(v, u, w);
	}
	for (int i = 1; i <= m; i++)
		cin >> ask[i];
	get_focus(1, 0), solve(root);
	for (int i = 1; i <= m; i++)
		cout << (ans[i] ? "AYE\n" : "NAY\n");
	return 0;
}

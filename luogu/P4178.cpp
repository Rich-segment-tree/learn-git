//Tree
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define mem(a,b) memset(a,b,sizeof(a))
#define debug(x) cerr<<#x<<'='<<x<<' '
#define int ll
const int N = 40010, M = N;
int n, k;
int ans;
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
int sum, root;//子树的大小,子树的重心。
int dis[N];//某个节点到其子树中节点的距离
int dp[N], siz[N];//dp 用于存储子树的最大不平衡度,pd 用于标记某个距离是否被当前子树覆盖,siz 存储子树的大小。
int sta[N], top;
int tmp[N];//临时存储距离值,用于后续处理
bool vis[N];
void get_focus(int u, int f) {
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
void get_dis(int u, int f) { //递归地计算从 u 到其子树中所有节点的距离,并将这些距离存储在 sta 栈中
	sta[++top] = dis[u];
	for (int i = C.head[u]; ~i; i = C.e[i].nxt) {
		int v = C.e[i].v, w = C.e[i].w;
		if (v == f || vis[v]) continue;
		dis[v] = dis[u] + w;
		get_dis(v, u);
	}
}
int calc(int u, int w) { //遍历子树并计算距离,检查是否存在满足条件的路径。
	top = 0, dis[u] = w, get_dis(u, 0);
	sort(sta + 1, sta + top + 1);
	int l = 1, r = top, res = 0;
	while (l <= r) {
		if (sta[l] + sta[r] <= k) {
			res += r - l;
			l++;
		}
		else r--;
	}
	return res;
}
void solve(int u) { //以 u 为根的子树,遍历所有未访问的子树
	vis[u] = 1, ans += calc(u, 0);
	for (int i = C.head[u]; ~i; i = C.e[i].nxt) {
		int v = C.e[i].v;
		if (vis[v]) continue;
		ans -= calc(v, C.e[i].w);
		dp[0] = n, sum = siz[v], root = 0;
		get_focus(v, 0), solve(root);
	}
}
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin >> n;
	dp[0] = sum = n;
	for (int i = 1, u, v, w; i < n; i++) {
		cin >> u >> v >> w;
		C.add_edge(u, v, w);
		C.add_edge(v, u, w);
	}
	cin >> k;
	get_focus(1, 0);
	solve(root);
	cout << ans;
	return 0;
}

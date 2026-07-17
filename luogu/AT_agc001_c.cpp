//[AGC001C] Shorten Diameter
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef unsigned int uint;
typedef string str;
#define mem(a,b) memset(a,b,sizeof(a))
#define debug(x) cerr<<#x<<'='<<x<<' '
#define int ll
const int N = 20010, M = N, INF = 1e10;
int n, k;
struct Chain_Forward_Star {
	struct edge {
		int v, w, nxt;
	} e[M << 1];//边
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
struct lingjiebiao {
	int l, r;
} ee[M];
int res;
void dfs(int u, int f, int dis, int len) {
	if (dis > len) res++;
	for (int i = C.head[u]; ~i; i = C.e[i].nxt) {
		int v = C.e[i].v;
		if (v == f) continue;
		dfs(v, u, dis + 1, len);
	}
}
signed main() {
	cin >> n >> k;
	for (int i = 1, x, y; i < n; i++) {
		cin >> x >> y;
		C.add_edge(x, y);
		C.add_edge(y, x);
		ee[i].l = x, ee[i].r = y;
	}
	int ans = INF;
	if (k % 2 == 0) { //每个点为中点，向外延伸k/2，找到不能延伸到的点，那些就是要删除的
		for (int i = 1; i <= n; i++) {
			dfs(i, 0, 0, k / 2);
			ans = min(ans, res);
			res = 0;
		}
	}
	else { //每个边的两端为中点，向外延伸(k-1)/2，找到不能延伸到的点，那些就是要删除的
		for (int i = 1; i < n; i++) {
			int a = ee[i].l, b = ee[i].r;
			dfs(a, b, 0, (k - 1) / 2);
			dfs(b, a, 0, (k - 1) / 2);
			ans = min(ans, res);
			res = 0;
		}
	}
	cout << ans;
	return 0;
}

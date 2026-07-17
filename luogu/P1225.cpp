//Dis
#include <bits/stdc++.h>
using namespace std;
#define il inline
#define gc() getchar()
#define pc(x) putchar(x)
il int re() {int s = 0; bool w = 0; char c = gc(); while (!isdigit(c)) {if (c == '-')w = 1; c = gc();} while (isdigit(c))s = (s << 1) + (s << 3) + c - 48, c = gc(); return w ? -s : s;}
template<typename T>
il void pr(T x) {if (x < 0)pc('-'), x = -x; if (x > 9)pr(x / 10); pc(x % 10 + 48); return;}

int n, m;
const int N = 20010, M = N;
int depth[N];//深度
int dis[N];//到根节点的距离
int fa[N][30];//fa[i][j]为i的(2^j)的父亲
int Log2[N];//减小常数
struct Chain_Forward_Star { //链式前向星
	struct edge {
		int ver;//终点
		int Next;//下一条边的编号
		int weight;//权值
	} e[M << 1]; //边
	int head[N], idx;
	il void init() { //链式前向星初始化
		memset(head, 0xff, sizeof(head));
		idx = 0;
		return;
	}
	il void add_edge(int u, int v, int w) { //链式前向星加边
		e[++idx].ver = v;
		e[idx].weight = w;
		e[idx].Next = head[u];
		head[u] = idx;
		return;
	}
} C;
il void dfs(int u) { //当前的,父亲,边的长度
	for (int i = C.head[u]; ~i; i = C.e[i].Next) {
		int now = C.e[i].ver;
		if (!depth[now]) {
			depth[now] = depth[u] + 1;
			fa[now][0] = u;
			dis[now] = dis[u] + C.e[i].weight;
			dfs(now);
		}
	}
	return;
}
il int LCA(int x, int y) { //求x和y的最近公共祖先
	if (depth[x] < depth[y])
		swap(x, y);
	int s = Log2[depth[x] - depth[y]];
	while (s >= 0) {
		if (depth[fa[x][s]] >= depth[y])
			x = fa[x][s];
		s--;
	}
	if (x == y)
		return x;
	s = Log2[depth[x]];
	while (s >= 0) {
		if (fa[x][s] != fa[y][s])
			x = fa[x][s],
			y = fa[y][s];
		s--;
	}
	return fa[x][0];
}
il int query(int x, int y) {
	int lca = LCA(x, y);
	return dis[x] + dis[y] - (dis[lca] << 1);
}
int main() {
	C.init();
	n = re(), m = re();
	for (int i = 1; i < n; i++) {
		int u = re(), v = re(), w = re();
		C.add_edge(u, v, w);
		C.add_edge(v, u, w);
	}
	for (int i = 2; i <= n; i++)
		Log2[i] = Log2[i >> 1] + 1;
	depth[1] = 1;
	dfs(1);
	for (int i = 1; i <= n; i++)
		for (int j = 1; j <= 25; j++)
			fa[i][j] = fa[fa[i][j - 1]][j - 1];
	while (m--) {
		int x = re(), y = re();
		pr(query(x, y));
		pc('\n');
	}
	return 0;
}

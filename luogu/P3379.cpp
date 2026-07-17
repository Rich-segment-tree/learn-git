//
#include <bits/stdc++.h>
using namespace std;
#define il inline
#define gc() getchar()
#define pc(x) putchar(x)
il int re() {int s = 0; bool w = 0; char c = gc(); while (!isdigit(c)) {if (c == '-')w = 1; c = gc();} while (isdigit(c))s = (s << 1) + (s << 3) + c - 48, c = gc(); return w ? -s : s;}
template<typename T>
il void pr(T x) {if (x < 0)pc('-'), x = -x; if (x > 9)pr(x / 10); pc(x % 10 + 48); return;}

int n, m, s;
const int N = 500010, M = N;
struct Chain_Forward_star {
	struct edge {
		int ver, Next;
	} e[M << 1];
	int head[N], idx;
	il void init() {
		memset(head, 0xff, sizeof(head));
		idx = 0;
		return;
	}
	il void add_edge(int u, int v) {
		e[++idx].ver = v;
		e[idx].Next = head[u];
		head[u] = idx;
		return;
	}
} C;
int depth[N], Log2[N];
int fa[N][30];
il void dfs(int now, int f) {
	depth[now] = depth[f] + 1;
	fa[now][0] = f;
	for (int i = 1; i <= 25; i++)
		fa[now][i] = fa[fa[now][i - 1]][i - 1];
	for (int i = C.head[now]; ~i; i = C.e[i].Next) {
		int v = C.e[i].ver;
		if (v == f)
			continue;
		dfs(v, now);
	}
	return;
}
il int LCA(int x, int y) {
	if (x == y)
		return x;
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
int main() {
	C.init();
	n = re(), m = re(), s = re();
	for (int i = 1; i < n; i++) {
		int u = re(), v = re();
		C.add_edge(u, v);
		C.add_edge(v, u);
	}
	for (int i = 2; i <= n; i++)
		Log2[i] = Log2[i >> 1] + 1;
	dfs(s, s);
	while (m--) {
		int x = re(), y = re();
		pr(LCA(x, y)), pc('\n');
	}
	return 0;
}


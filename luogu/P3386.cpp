//【模板】二分图最大匹配
#include <bits/stdc++.h>
using namespace std;
#define il inline
#define gc() getchar()
#define pc(x) putchar(x)
il int re() {int s = 0; bool w = 0; char c = gc(); while (!isdigit(c)) {if (c == '-')w = 1; c = gc();} while (isdigit(c))s = (s << 1) + (s << 3) + c - 48, c = gc(); return w ? -s : s;}
template<typename T>
il void pr(T x) {if (x < 0)pc('-'), x = -x; if (x > 9)pr(x / 10); pc(x % 10 + 48); return;}

const int N = 510, M = 50010;
int n, m, e, ans;
struct Chain_Forward_Star { //链式前向星
	struct edge {
		int ver;//终点
		int Next;//下一条边的编号
	} e[M]; //边
	int head[N], idx;
	il void init() { //链式前向星初始化
		memset(head, 0xff, sizeof(head));
		idx = 0;
		return;
	}
	il void add_edge(int u, int v) { //链式前向星加边
		e[++idx].ver = v;
		e[idx].Next = head[u];
		head[u] = idx;
		return;
	}
} C;
int marry[N];
bool vis[N];
il bool dfs(int u) {
	for (int i = C.head[u]; ~i; i = C.e[i].Next) {
		int v = C.e[i].ver;
		if (vis[v])
			continue;
		vis[v] = 1;
		if (!marry[v] || dfs(marry[v])) {
			marry[v] = u;
			return 1;
		}
	}
	return 0;
}
int main() {
	C.init();
	n = re(), m = re(), e = re();
	for (int i = 1; i <= e; i++) {
		int u = re(), v = re();
		C.add_edge(u, v);
	}
	for (int i = 1; i <= n; i++) {
		memset(vis, 0, sizeof(vis));
		if (dfs(i))
			ans++;
	}
	pr(ans);
	return 0;
}


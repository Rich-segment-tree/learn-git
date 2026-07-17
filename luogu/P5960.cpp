//【模板】差分约束
#include <bits/stdc++.h>
using namespace std;
#define il inline
#define gc() getchar()
#define pc(x) putchar(x)
il int re() {int s = 0; bool w = 0; char c = gc(); while (!isdigit(c)) {if (c == '-')w = 1; c = gc();} while (isdigit(c))s = (s << 1) + (s << 3) + c - 48, c = gc(); return w ? -s : s;}
template<typename T>
il void pr(T x) {if (x < 0)pc('-'), x = -x; if (x > 9)pr(x / 10); pc(x % 10 + 48); return;}

int n, k;
const int N = 5010, M = N;
struct Chain_Forward_Star { //链式前向星
	struct edge {
		int ver;//终点
		int Next;//下一条边的编号
		int weight;//权值
	} e[(M << 1) + N]; //边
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
int dis[N];//距离
int cnt[N];//入队次数
bool vis[N];//是否在队列里
il bool SPFA(int s) { //返回1则有负环
	for (int i = 1; i <= n; i++)
		dis[i] = INT_MAX;
	dis[s] = 0;
	queue<int> q;
	vis[s] = 1;
	q.push(s);
	while (!q.empty()) {
		int u = q.front();
		q.pop();
		vis[u] = 0;
		for (int i = C.head[u]; ~i; i = C.e[i].Next) {
			int v = C.e[i].ver, w = C.e[i].weight;
			if (dis[v] > dis[u] + w) {
				dis[v] = dis[u] + w;
				if (!vis[v]) {
					cnt[v]++;
					if (cnt[v] > n + 1)
						return 1;
					q.push(v), vis[v] = 1;
				}
			}
		}
	}
	return 0;
}
int main() {
	C.init();
	n = re(), k = re();
	for (int i = 1; i <= n; i++) //超级源点
		C.add_edge(0, i, 0);
	for (int i = 1; i <= k; i++) {
		int a = re(), b = re(), c = re();
		C.add_edge(b, a, c);
	}
	if (SPFA(0))
		puts("NO");
	else {
		for (int i = 1; i <= n; i++)
			pr(dis[i]), pc(' ');
	}
	return 0;
}

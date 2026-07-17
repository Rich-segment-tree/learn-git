//【模板】拓扑排序 / 家谱树
#include <bits/stdc++.h>
using namespace std;
#define il inline
#define gc() getchar()
#define pc(x) putchar(x)
il int re() {int s = 0; bool w = 0; char c = gc(); while (!isdigit(c)) {if (c == '-')w = 1; c = gc();} while (isdigit(c))s = (s << 1) + (s << 3) + c - 48, c = gc(); return w ? -s : s;}
template<typename T>
il void pr(T x) {if (x < 0)pc('-'), x = -x; if (x > 9)pr(x / 10); pc(x % 10 + 48); return;}

const int N = 110, M = N * N;
int n;
struct Chain_Forward_Star { //链式前向星
	struct edge {
		int ver;//终点
		int Next;//下一条边的编号
	} e[M << 1]; //边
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
};
struct Topological_Sorting { //拓扑排序
	int in[N];
	int ans[N], cnt;
	Chain_Forward_Star C;
	il void init() {
		memset(in, 0, sizeof(in));
		memset(ans, 0, sizeof(ans));
		cnt = 0;
		C.init();
		return;
	}
	il void topo() {
		queue<int> q;
		for (int i = 1; i <= n; i++)
			if (in[i] == 0) {
				q.push(i);
				ans[++cnt] = i;
			}
		while (!q.empty()) {
			int u = q.front();
			q.pop();
			for (int i = C.head[u]; ~i; i = C.e[i].Next) {
				int v = C.e[i].ver;
				in[v]--;
				if (in[v] == 0) {
					q.push(v);
					ans[++cnt] = v;
				}
			}
		}
		return;
	}
} T;
int main() {
	T.init();
	n = re();
	for (int i = 1; i <= n; i++) {
		int a = re();
		while (a) {
			T.C.add_edge(i, a);
			T.in[a]++;
			a = re();
		}
	}
	T.topo();
	for (int i = 1; i <= n; i++)
		pr(T.ans[i]), pc(' ');
	return 0;
}
/*
5
0
4 5 1 0
1 0
5 3 0
3 0
*/

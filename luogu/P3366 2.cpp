//
#include <bits/stdc++.h>
using namespace std;
#define il inline
typedef string str;
#define gc() getchar()
#define pc(x) putchar(x)
il int re() {int s = 0; bool w = 0; char c = gc(); while (!isdigit(c)) {if (c == '-')w = 1; c = gc();} while (isdigit(c))s = (s << 1) + (s << 3) + c - 48, c = gc(); return w ? -s : s;}
template<typename T>
il void pr(T x) {if (x < 0)pc('-'), x = -x; if (x > 9)pr(x / 10); pc(x % 10 + 48); return;}
il void ps(str x) {int l = x.length(), i = 0; for (; i < l; i++)pc(x[i]); return;}

const int N = 5010, M = 200010;
int n, m;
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
};

struct Prim { //最小生成树
	Chain_Forward_Star C;
	int dis[N];
	bool vis[N];
	struct node {
		int name, dis;
		il bool operator < (const node &x) const {
			return x.dis < dis;
		}
	};
	il void init() {
		C.init();
		memset(dis, 0, sizeof(dis));
		memset(vis, 0, sizeof(vis));
		return;
	}
	il int prim() {
		priority_queue<node> p;
		int ans = 0, tot = 0; //最小生成树边数
		for (int i = 1; i <= n; i++)
			dis[i] = INT_MAX;
		dis[1] = 0;
		p.push(node{1, 0});
		while (tot < n && !p.empty()) { //边数=点数-1
			node tmp = p.top();
			p.pop();
			int u = tmp.name;
			if (vis[u])
				continue;
			vis[u] = 1;
			tot++;
			ans += tmp.dis;
			for (int i = C.head[u]; ~i; i = C.e[i].Next) {
				int v = C.e[i].ver, w = C.e[i].weight;
				if (dis[v] > w) {
					dis[v] = w;
					p.push(node{v, w});
				}
			}
		}
		if (tot < n) //不连通
			return -1;
		return ans;
	}
} P;
int main() {
	P.init();
	n = re(), m = re();
	for (int i = 1; i <= m; i++) {
		int u = re(), v = re(), w = re();
		P.C.add_edge(u, v, w);
		P.C.add_edge(v, u, w);
	}
	int res = P.prim();
	if (res == -1)
		ps("orz");
	else
		pr(res);
	return 0;
}

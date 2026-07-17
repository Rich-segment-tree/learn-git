//【模板】割点（割顶）
#include <bits/stdc++.h>
using namespace std;
#define il inline
typedef long long ll;
typedef unsigned long long ull;
typedef unsigned int uint;
typedef string str;
#define mem(a,b) memset(a,b,sizeof(a))
#define rep(i,x,y) for(int i=x;i<=y;i++)
#define pre(i,x,y) for(int i=x;i>=y;i--)
#define average(x,y) (((x)&(y))+(((x)^(y))>>1))
#define pow2(x) ((((x)&((x)-1))==0)&&((x)!=0))
#define swap(x,y) x=x^y,y=x^y,x=x^y
#define debug(x) cerr<<#x<<'='<<x<<' '
#define gc() getchar()
#define pc(x) putchar(x)

template<typename T>il void re(T &x) {x = 0; bool w = 0; char c = gc(); while (!isdigit(c)) {if (c == '-')w = 1; c = gc();} while (isdigit(c))x = (x << 1) + (x << 3) + c - 48, c = gc(); w ? x = -x : 0; return;}
template<typename T, typename ...T1>il void re(T &x, T1&...y) {re(x), re(y...); return;}
template<typename T>il void pr(T x) {if (x < 0)pc('-'), x = (~x + 1); if (x > 9)pr(x / 10); pc(x % 10 + 48); return;}
template<typename T>il T abs(T x) {int y = x >> ((sizeof(x) << 3) -1); return (x + y)^y;}

const int N = 20010, M = 100010;
int n, m;
struct Chain_Forward_Star { //链式前向星
	struct edge {
		int ver;
		int Next;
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
int dfn[N], low[N], timestamp;
//bool vis[N];
bool cutvertex[N];//是否是割点
int ans;

il void tarjan(int u, int fa) {
	//	vis[u]=1;
	dfn[u] = low[u] = ++timestamp;
	int son = 0;
	for (int i = C.head[u]; ~i; i = C.e[i].Next) {
		int v = C.e[i].ver;
		if (!dfn[v]) {
			son++;
			tarjan(v, u);
			low[u] = min(low[u], low[v]);
			if (fa != u && low[v] >= dfn[u] && son && !cutvertex[u]) {
				cutvertex[u] = 1;
				ans++;
			}
		}
		else if (v != fa)
			low[u] = min(low[u], dfn[v]);
	}
	if (fa == u && son >= 2 && !cutvertex[u]) {
		cutvertex[u] = 1;
		ans++;
	}
	return;
}
int main() {
	C.init();
	re(n, m);
	rep(i, 1, m) {
		int x, y;
		re(x, y);
		C.add_edge(x, y);
		C.add_edge(y, x);
	}
	rep(i, 1, n) {
		if (!dfn[i]) {
			timestamp = 0;
			tarjan(i, i);
		}
	}
	pr(ans), pc('\n');
	rep(i, 1, n) {
		if (cutvertex[i])
			pr(i), pc(' ');
	}
	return 0;
}

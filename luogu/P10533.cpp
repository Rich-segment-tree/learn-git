//[Opoi 2024] �Ⱥ�����
#include <bits/stdc++.h>
using namespace std;
#define il inline
typedef long long ll;
typedef unsigned long long ull;
typedef unsigned int uint;
typedef string str;
#define int ll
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

const int N = 510, M = N;
int n;
ll sum;
struct Chain_Forward_Star { //��ʽǰ����
	struct edge {
		int ver;
		int Next;//��һ���ߵı��
	} e[M << 1];
	int head[N], idx;
	il void init() { //��ʼ��
		memset(head, 0xff, sizeof(head));
		idx = 0;
		return;
	}
	il void add_edge(int u, int v) { //�ӱ�
		e[++idx].ver = v;
		e[idx].Next = head[u];
		head[u] = idx;
		return;
	}
} C;
struct node {
	int x, y;
} c[N]; //����
il double getdis(int x1, int y1, int x2, int y2) {
	int a = abs(x1 - x2), b = abs(y1 - y2);
	return sqrt(a * a + b * b);
}
struct Dijkstra { //���·
	int dis[N];//����
	bool vis[N];//���
	struct node {
		int name, dis;
		il bool operator <(const node &x)const {
			return x.dis < dis;
		}
	};
	il void init() {
		memset(vis, 0, sizeof(vis));
		memset(dis, 0, sizeof(dis));
		C.init();
		return;
	}
	il void dijkstra(int s) { //���·
		for (int i = 1; i <= n; i++)
			dis[i] = INT_MAX; //��ʼ��Ϊ���ֵ
		dis[s] = 0;
		priority_queue<node> p;
		p.push(node{s, 0});
		while (!p.empty()) {
			node tmp = p.top();
			p.pop();
			int u = tmp.name;
			if (vis[u])
				continue;
			vis[u] = 1;
			for (int i = C.head[u]; ~i; i = C.e[i].Next) {
				int v = C.e[i].ver;
				if (dis[u] + 1 < dis[v]) {
					dis[v] = dis[u] + 1;
					if (!vis[v])
						p.push(node{v, dis[v]});
				}
			}
		}
		return;
	}
} D;
signed main() {
	D.init();
	re(n);
	c[0].x = c[0].y = 0;
	rep(i, 1, n) {
		re(c[i].x, c[i].y);
	}
	rep(i, 1, n) {
		double disi0 = getdis(c[i].x, c[i].y, 0, 0);
		double disij = 99999999.9;
		int v = 0;
		rep(j, 0, n) {
			if (i == j) continue;
			double disij1 = getdis(c[i].x, c[i].y, c[j].x, c[j].y);
			double disj0 = getdis(c[j].x, c[j].y, 0, 0);
			if (disj0 <= disi0) {
				if (disij1 < disij) {
					v = j;
					disij = disij1;
				}
			}
		}
		C.add_edge(i, v);
		C.add_edge(v, i);
	}
	D.dijkstra(0);
	rep(i, 0, n) {
		sum += D.dis[i];
		sum++;
	}
	if (sum & 1)
		puts("No");
	else
		puts("Yes");
	return 0;
}

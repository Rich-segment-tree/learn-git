//��ģ�塿Floyd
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
//const int Z=1<<20;
//char buf[Z],*p1=buf,*p2=buf,obuf[Z],*p3=obuf;
//#define gc() p1==p2&&(p2=(p1=buf)+fread(buf,1,Z,stdin),p1==p2)?EOF:*p1++
//#define clear_obuf fwrite(obuf,p3-obuf,1,stdout)
//#define pc(x) (p3-obuf<Z)?(*p3++=x):(clear_obuf,p3=obuf,*p3++=x)

//ifstream is(".in",ios::in);
//ofstream os("out",ios::out);
//#define cin is
//#define cout os
template<typename T>il void re(T &x) {x = 0; bool w = 0; char c = gc(); while (!isdigit(c)) {if (c == '-')w = 1; c = gc();} while (isdigit(c))x = (x << 1) + (x << 3) + c - 48, c = gc(); w ? x = -x : 0; return;}
template<typename T, typename ...T1>il void re(T &x, T1&...y) {re(x), re(y...); return;}
template<typename T>il void pr(T x) {if (x < 0)pc('-'), x = (~x + 1); if (x > 9)pr(x / 10); pc(x % 10 + 48); return;}
template<typename T>il T abs(T x) {int y = x >> ((sizeof(x) << 3) -1); return (x + y)^y;}

const int N = 110, M = 5000;
int n, m;
struct Chain_Forward_Star { //��ʽǰ����
	struct edge {
		int ver;
		int Next;//��һ���ߵı��
		int weight;
	} e[M << 1];
	int head[N], idx;
	il void init() { //��ʼ��
		memset(head, 0xff, sizeof(head));
		idx = 0;
		return;
	}
	il void add_edge(int u, int v, int w) { //�ӱ�
		e[++idx].ver = v;
		e[idx].weight = w;
		e[idx].Next = head[u];
		head[u] = idx;
		return;
	}
} C;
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
				int v = C.e[i].ver, w = C.e[i].weight;
				if (dis[u] + w < dis[v]) {
					dis[v] = dis[u] + w;
					if (!vis[v])
						p.push(node{v, dis[v]});
				}
			}
		}
		return;
	}
} D;
int main() {
	re(n, m);
	C.init();
	rep(i, 1, m) {
		int u, v, w;
		re(u, v, w);
		C.add_edge(u, v, w);
		C.add_edge(v, u, w);
	}
	rep(i, 1, n) {
		D.init();
		D.dijkstra(i);
		rep(j, 1, n) {
			pr(D.dis[j]), pc(' ');
		}
		pc('\n');
	}
	return 0;
}

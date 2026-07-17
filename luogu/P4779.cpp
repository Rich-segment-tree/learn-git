//��ģ�塿��Դ���·������׼�棩
#include <bits/stdc++.h>
using namespace std;
#define il inline
typedef long long ll;
typedef string str;
#define gc() getchar()
#define pc(x) putchar(x)

il ll re() {ll s = 0, w = 1; char c = gc(); while (!isdigit(c)) {if (c == '-')w = -1; c = gc();} while (isdigit(c)) {s = (s << 1) + (s << 3) + c - 48; c = gc();} return s * w;}
il void p(ll x) {if (x < 0) {pc('-'); x = -x;} if (x >= 10)p(x / 10); pc(x % 10 + 48);}
il void ps(str x) {int l = x.length(), i = 0; for (; i < l; i++)pc(x[i]);}

ll n, m, s;
const ll N = 100010, M = 1000010;
struct EDGE {
	ll ver;//�յ�
	ll Next;//��һ����
	ll weight;//Ȩֵ
} e[M];
ll head[N], idx;

il void add_edge(ll u, ll v, ll w) {
	e[++idx].ver = v;
	e[idx].weight = w;
	e[idx].Next = head[u];
	head[u] = idx;
}

ll dis[N];
bitset<N> vis;
struct node {
	ll name, dis;
	bool operator <(const node &x)const {
		return x.dis < dis;
	}
};

il void Dijkstra(ll s) { //�����յ�
	vis.reset();
	for (ll i = 1; i <= n; i++) dis[i] = LLONG_MAX; //��ʼ��
	dis[s] = 0;
	priority_queue<node> p;
	p.push(node{s, 0});
	while (!p.empty()) {
		node tmp = p.top();
		p.pop();
		ll u = tmp.name;
		if (vis[u]) continue;
		vis[u] = 1;
		for (ll i = head[u]; ~i; i = e[i].Next) {
			ll v = e[i].ver, w = e[i].weight;
			if (dis[u] + w < dis[v]) {
				dis[v] = dis[u] + w;
				if (!vis[v])
					p.push(node{v, dis[v]});
			}
		}
	}
}

int main() {
	memset(head, -1, sizeof(head)); //��ʼ��
	n = re(), m = re(), s = re();
	for (ll i = 1; i <= m; i++) { //�ӱ�
		ll u = re(), v = re(), w = re();
		add_edge(u, v, w);
	}
	Dijkstra(s);
	for (ll i = 1; i <= n; i++)
		ps(to_string(dis[i]) + ' ');
	return 0;
}

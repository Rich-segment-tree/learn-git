//Anton and Tree
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef unsigned int uint;
typedef string str;
#define mem(a,b) memset(a,b,sizeof(a))
#define debug(x) cerr<<#x<<'='<<x<<' '
//ifstream is("color.in",ios::in);
//ofstream os("color.out",ios::out);
//#define cin is
//#define cout os
const int N = 200010, M = N;
int n;
struct Chain_Forward_Star {
	struct edge {
		int v, w, nxt;
	} e[M << 1];
	int head[N], idx;
	Chain_Forward_Star(): idx(0) {
		memset(head, -1, sizeof(head));
	}
	void add_edge(int u, int v, int w = 1) {
		e[++idx] = edge{v, w, head[u]};
		head[u] = idx;
	}
} C;
bitset<N> color;
int dis[N];
int max_dis;
int p;//×îÔ¶µã´¢´æÔÚp
void dfs(int u, int f) {
	for (int i = C.head[u]; ~i; i = C.e[i].nxt) {
		int v = C.e[i].v, w = C.e[i].w;
		if (v == f) continue;
		dis[v] = dis[u] + w;
		if (dis[v] > max_dis) {
			max_dis = dis[v];
			p = v;
		}
		dfs(v, u);
	}
}
int ans;
int main() {
	cin >> n;
	for (int i = 1, a; i <= n; i++) {
		cin >> a;
		color[i] = a & 1;
	}
	for (int i = 1, u, v; i < n; i++) {
		cin >> u >> v;
		C.add_edge(u, v, color[u] == color[v] ? 0 : 1);
		C.add_edge(v, u, color[u] == color[v] ? 0 : 1);
	}
	dfs(1, 0);
	int x = p;
	dis[p] = 0;
	max_dis = 0;
	dfs(x, 0);
	//	cout << x << '\n';
	//	cout << p << '\n';
	cout << (max_dis + 1) / 2 << '\n';
	return 0;
}

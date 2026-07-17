//
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(int i = (a); i >= (b); --i)
#define il inline
#define mp make_pair
#define popb pop_back
#define popf pop_front
#define pushb push_back
#define pushf push_front
#define fir first
#define sec second
#define mem(a,b) memset(a, b, sizeof(a))
#define debug(x) cerr << #x << '=' << x << ' '
//#define int ll
//#define double ldb
const int N = 1010;
int n;
vector<int> e[N];
int fa[N], depth[N], vis[N];
int node[N], ans;
void mark(int u, int fa, int dis) {
	if (dis > 2) return;
	vis[u] = true;
	for (auto v : e[u])
		if (v != fa)
			mark(v, u, dis + 1);
}
bool cmp(int a, int b) {
	return depth[a] > depth[b];
}
int main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> n;
	fa[1] = 1;
	rep(i, 2, n) {
		cin >> fa[i];
		e[i].emplace_back(fa[i]);
		e[fa[i]].emplace_back(i);//建立双向边
		depth[i] = depth[fa[i]] + 1;//计算深度
	}
	//深度越深的节点的爷爷一定是对于这个节点最优秀的
	rep(i, 1, n) node[i] = i;
	sort(node + 1, node + n + 1, cmp);
	rep(i, 1, n) {
		if (vis[node[i]]) continue;
		mark(fa[fa[node[i]]], 0, 0);
		ans++;
	}
	cout << ans;
	return 0;
}

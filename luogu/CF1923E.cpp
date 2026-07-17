//神奇的天路
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef unsigned int uint;
typedef string str;
#define mem(a,b) memset(a,b,sizeof(a))
#define debug(x) cerr<<#x<<'='<<x<<' '
#define int ll
//ifstream is("path.in", ios::in);
//ofstream os("path.out", ios::out);
//#define cin is
//#define cout os
const int N = 200010, M = N;
int n, ans;
int w[N];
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
		return;
	}
} C;
int cnt[N];
void dfs(int u, int fa) {
	int f = cnt[w[u]];
	ans += f;
	for (int i = C.head[u]; ~i; i = C.e[i].nxt) {
		cnt[w[u]] = 1;
		int v = C.e[i].v;
		if (v == fa) continue;
		dfs(v, u);
	}
	cnt[w[u]] = f + 1;
	return ;
}
int t;
signed main() {
	cin >> t;
	while (t--) {
		memset(C.head, -1, sizeof(C.head));
		memset(cnt, 0, sizeof(cnt));
		C.idx = 0;
		cin >> n;
		for (int i = 1; i <= n; i++)
			cin >> w[i];
		C.idx = 0;
		for (int i = 1; i < n; i++) {
			int u, v;
			cin >> u >> v;
			C.add_edge(u, v);
			C.add_edge(v, u);
		}
		dfs(1, 0);
		cout << ans << '\n';
		ans = 0;
	}
	return 0;
}

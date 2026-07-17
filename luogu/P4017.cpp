//Ë«É«Çò
//#pragma GCC optimize("Ofast")
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define mem(a,b) memset(a,b,sizeof(a))
#define debug(x) cerr<<#x<<'='<<x<<' '
#define int ll
const int N = 5010, M = 500010;
const int MOD = 80112002;
int n, m;
int in[N], sum[N];
int ans;
struct Chain_Forward_Star {
	struct edge {
		int v, w, nxt;
	} e[M];
	int head[N], idx;
	Chain_Forward_Star() {
		clear();
	}
	void clear() {
		idx = 0;
		memset(head, -1, sizeof head);
	}
	void add_edge(int u, int v, int w = 1) {
		e[++idx] = {v, w, head[u]};
		head[u] = idx;
	}
} C;
int dfs(int u) {
	int res = 0;
	if (C.head[u] == -1) return 1;
	for (int i = C.head[u]; ~i; i = C.e[i].nxt) {
		int v = C.e[i].v;
		if (sum[v])
			res += sum[v], res %= MOD;
		else {
			sum[v] = dfs(v);
			sum[v] %= MOD;
			res += sum[v], res %= MOD;
		}
	}
	return res % MOD;
}
signed main() {
	ios::sync_with_stdio(0);
	cin.tie(0), cout.tie(0);
	cin >> n >> m;
	for (int i = 1, x, y; i <= m; ++i) {
		cin >> x >> y;
		C.add_edge(x, y);
		++in[y];
	}
	for (int i = 1; i <= n; i++)
		if (in[i] == 0)
			ans = (ans + dfs(i)) % MOD;
	cout << ans % MOD;
	return 0;
}

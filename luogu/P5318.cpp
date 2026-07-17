//【深基18.例3】查找文献
#include <bits/stdc++.h>
using namespace std;
#define il inline
typedef long long ll;
const ll O = 1 << 20;
char buf[O], *p1 = buf, *p2 = buf, obuf[O], *p3 = obuf;
#define gc() p1==p2&&(p2=(p1=buf)+fread(buf,1,O,stdin),p1==p2)?EOF:*p1++
#define pc(x) (p3-obuf<O)?(*p3++=x):(fwrite(obuf,p3-obuf,1,stdout),p3=obuf,*p3++=x)
#define write fwrite(obuf,p3-obuf,1,stdout);

il ll re() {ll s = 0, w = 1; char c = gc(); while (!isdigit(c)) {if (c == '-')w = -1; c = gc();} while (isdigit(c)) {s = (s << 1) + (s << 3) + c - 48; c = gc();} return s * w;}
il void p(ll x) {if (x < 0) {pc('-'); x = -x;} if (x >= 10)p(x / 10); pc(x % 10 + 48);}

ll n, m;
const ll N = 100010;
vector<ll> e[N];
bool vis[N];

il void dfs(ll u, ll cnt) { //所在节点和已遍历过的节点个数
	vis[u] = 1;
	p(u), pc(' ');
	if (cnt == n)
		return;
	ll len = e[u].size();
	for (ll i = 0; i < len; i++) {
		if (!vis[e[u][i]])
			dfs(e[u][i], cnt + 1);
	}
}

il void bfs(ll u) {
	memset(vis, 0, sizeof(vis));
	vis[u] = 1;
	queue<ll> q;
	q.push(u);
	while (!q.empty()) {
		ll v = q.front();
		q.pop();
		p(v), pc(' ');
		ll len = e[v].size();
		for (ll i = 0; i < len; i++)
			if (!vis[e[v][i]]) {
				vis[e[v][i]] = 1;
				q.push(e[v][i]);
			}
	}
}
int main() {
	n = re(), m = re();
	for (ll i = 1; i <= m; i++) {
		ll uu = re(), vv = re();
		e[uu].push_back(vv);
	}
	for (ll i = 1; i <= n; i++)
		sort(e[i].begin(), e[i].end());
	dfs(1, 0);
	pc('\n');
	bfs(1);
	write
	return 0;
}

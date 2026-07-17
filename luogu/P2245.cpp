//星际导航
#include <bits/stdc++.h>
using std::cin;
using std::cout;
using std::max;
using std::min;
using std::swap;
using ll = long long;
using ull = unsigned long long;
using uint = unsigned int;
using db = double;
using ldb = long double;
using str = std::string;
using pii = std::pair<int, int>;
using pll = std::pair<ll, ll>;
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(int i = (a); i >= (b); --i)
#define mp make_pair
#define ft first
#define sd second
#define ppb pop_back
#define ppf pop_front
#define pb push_back
#define pf push_front
#define eb emplace_back
#define ef emplace_front
#define clr clear
#define ins insert
#define ers erase
#define Mem(a, b) memset(a, b, sizeof a)
#define Copy(a, b) memcpy(a, b, sizeof b)
#define Debug(x) std::cerr << #x << '=' << x << ' '
#define File(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
#define tplTp template<typename Tp>
#define tplTpArgs template<typename Tp, typename Args>
#define il inline
#define cil constexpr inline
tplTpArgs il void Max(Tp &x, Args y) { if (x < y) x = y; }
tplTpArgs il void Min(Tp &x, Args y) { if (x > y) x = y; }
const ll P = 1e9 + 7;
tplTpArgs il void ModAdd(Tp &x, Args y) { x += y; if (x >= P) x -= P; if (x < 0) x += P; }
tplTpArgs il void ModSub(Tp &x, Args y) { x -= y; if (x < 0) x += P; }
tplTpArgs il void ModMul(Tp &x, Args y) { (x *= y) %= P; if (x < 0) x += P; }
// #define int ll
// #define double ldb
const int MAXN = 1e5 + 5, MAXM = 3e5 + 5;
int n, m, q;
struct Edge {
	int u, v, w;
	bool operator < (const Edge &oth) const {
		return w < oth.w;
	}
} e[MAXM];
std::vector<int> g[MAXN << 1];
int cnt, w[MAXN << 1];
int f[MAXN << 1];
int Find(int x) { return x == f[x] ? x : f[x] = Find(f[x]); }
int dep[MAXN << 1], fa[MAXN << 1], son[MAXN << 1], siz[MAXN << 1];
void Dfs1(int u, int f) {
	dep[u] = dep[f] + 1;
	siz[u] = 1;
	son[u] = 0;
	fa[u] = f;
	for (int v : g[u]) {
		if (v == f) continue;
		Dfs1(v, u);
		siz[u] += siz[v];
		if (siz[v] > siz[son[u]]) son[u] = v;
	}
}
int top[MAXN << 1];
void Dfs2(int u, int topf) {
	top[u] = topf;
	if (!son[u]) return;
	Dfs2(son[u], topf);
	for (int v : g[u]) {
		if (v == fa[u] || v == son[u]) continue;
		Dfs2(v, v);
	}
}
int Lca(int x, int y) {
	if (x == y) return x;
	while (top[x] != top[y]) {
		if (dep[top[x]] < dep[top[y]]) swap(x, y);
		x = fa[top[x]];
	}
	return (dep[x] < dep[y] ? x : y);
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m;
	cnt = n;
	for (int i = 1, a, b, l; i <= m; ++i) {
		cin >> a >> b >> l;
		e[i] = {a, b, l};
	}
	for (int i = 1; i <= (n << 1); ++i) f[i] = i;
	std::sort(e + 1, e + m + 1);
	int tot = 0;
	for (int i = 1; i <= m; ++i) {
		int x = e[i].u, y = e[i].v;
		x = Find(x), y = Find(y);
		if (x == y) continue;
		f[x] = f[y] = ++cnt;
		g[cnt].push_back(x);
		g[cnt].push_back(y);
		g[x].push_back(cnt);
		g[y].push_back(cnt);
		w[cnt] = e[i].w;
		++tot;
		if (tot == n - 1) break;
	}
	for (int i = cnt; i > n; --i)
		if (!dep[i]) Dfs1(i, 0), Dfs2(i, i); // 最后的根的编号最大
	cin >> q;
	while (q--) {
		int a, b;
		cin >> a >> b;
		if (Find(a) != Find(b)) cout << "impossible\n";
		else cout << w[Lca(a, b)] << '\n';
	}
	return 0;
}
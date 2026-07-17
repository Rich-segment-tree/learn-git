//Count on a tree II/【模板】树分块
#include <bits/stdc++.h>

#define tplTp template<typename Tp>
#define tplTpArgs template<typename Tp, typename Args>
#define tplKV template<typename Key, typename Value>

#define rep(i, a, b) for (int i = (a); i <= (b); ++i)
#define rep1(i, a, b) for (int i = (a); i < (b); ++i)
#define rep2(i, a, b, c) for (int i = (a); i <= (b); i += (c))
#define per(i, a, b) for (int i = (a); i >= (b); --i)
#define per1(i, a, b) for (int i = ((a) - 1); i >= b; --i)
#define per2(i, a, b, c) for (int i = (a); i >= b; i -= (c))
#define each(i, x) for (auto &i : x)
#define iter(i, x) for (auto i = x.begin(); i != x.end(); ++i)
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
#define si(c) (int)((c).size())
#define all(c) (c).begin(), (c).end()
#define Sort(v) sort(all(v))
#define Rev(v) reverse(all(v))
#define Unique(v) Sort(v), v.erase(unique(all(v)), (v).end())
#define Mem(a, b) memset(a, b, sizeof a)
#define il inline
using namespace std;

namespace Rich {
using std::cin;
using std::cout;
using std::cerr;
using std::endl;
using std::fixed;
using std::setprecision;
using std::flush;
using std::istream;
using std::ostream;
struct FastIO { FastIO() { cin.tie(nullptr)->sync_with_stdio(false); } } _;

using std::max;
using std::min;
tplTpArgs il void Max(Tp &x, Args y) { if (y > x) x = y; }
tplTpArgs il void Min(Tp &x, Args y) { if (y < x) x = y; }
using std::swap;
using std::fill;
using std::sort;
using std::reverse;
using std::unique;
using std::lower_bound;
using std::upper_bound;

using ll = long long;
using ull = unsigned long long;
using uint = unsigned int;
using db = double;
using ld = long double;
using str = std::string;
using std::pair;
using pii = pair<int, int>;
using pil = pair<int, ll>;
using pli = pair<ll, int>;
using pll = pair<ll, ll>;
tplTp using vec = std::vector<Tp>;
tplTp using que = std::queue<Tp>;
using std::deque;
using std::stack;
using std::priority_queue;
tplTp using maxheap = priority_queue<Tp>;
tplTp using minheap = priority_queue<Tp, vec<Tp>, std::greater<Tp> >;
using std::map;
tplKV using umap = std::unordered_map<Key, Value>;
using std::set;
tplTp using uset = std::unordered_set<Tp>;
using std::bitset;
using Graph = vec<vec<int> >;
using Tree = Graph;

static constexpr int inf = 0x3f3f3f3f;
static constexpr ll INF = 0x3f3f3f3f3f3f3f3fll;
} using namespace Rich;

#ifdef Rich1
#include "Debug.h"
#else
#define DBG(...)
#define DBGARR(x, l, r)
#endif
//#define int ll
//#define double ld

const int MAXN = 4e4 + 5;
int n, m, val[MAXN];
int blo;
bitset<MAXN> b[210][210];
Graph g;
int dep[MAXN], fa[MAXN][18];
void PreLCA(int u, int f) {
	dep[u] = dep[f] + 1;
	fa[u][0] = f;
	rep(i, 1, 17) fa[u][i] = fa[fa[u][i - 1]][i - 1];
	each(v, g[u]) {
		if (v == f) continue;
		PreLCA(v, u);
	}
}
int Lca(int x, int y) {
	if (x == y) return x;
	if (dep[x] < dep[y]) swap(x, y);
	per(i, 17, 0) if (dep[fa[x][i]] >= dep[y]) x = fa[x][i];
	if (x == y) return x;
	per(i, 17, 0) if (fa[x][i] != fa[y][i]) x = fa[x][i], y = fa[y][i];
	return fa[x][0];
}
int siz[MAXN];
int id[MAXN], pcnt; // 关键点的重编号
void Dfs0(int u) {
	siz[u] = 1;
	each(v, g[u]) {
		if (v == fa[u][0]) continue;
		Dfs0(v);
		siz[u] += siz[v];
	}
	if (siz[u] >= blo) id[u] = ++pcnt, siz[u] = 0;
}
bitset<MAXN> vis;
int cnt[MAXN];
void Dfs1(int u, int f, int st) {
	if (++cnt[val[u]] == 1) vis[val[u]] = 1;
	if (id[u] != 0) b[id[st]][id[u]] = vis;
	each(v, g[u]) {
		if (v == f) continue;
		Dfs1(v, u, st);
	}
	if (--cnt[val[u]] == 0) vis[val[u]] = 0;
}
int upkey[MAXN];
void Dfs2(int u, int lstkey) {
	if (id[u]) upkey[u] = lstkey, lstkey = u;
	each(v, g[u]) {
		if (v == fa[u][0]) continue;
		Dfs2(v, lstkey);
	}
}
void Solve() {
	cin >> n >> m;
	blo = sqrt(n);
	g.resize(n + 1);
	vec<int> lsh;
	rep(i, 1, n) cin >> val[i], lsh.push_back(val[i]);
	Unique(lsh);
	rep(i, 1, n) val[i] = lower_bound(all(lsh), val[i]) - lsh.begin();
	rep1(i, 1, n) {
		int u, v; cin >> u >> v;
		g[u].push_back(v);
		g[v].push_back(u);
	}
	PreLCA(1, 0);
	Dfs0(1);
	if (!id[1]) id[1] = ++pcnt;
	rep(i, 1, n)
	if (id[i])
		Dfs1(i, 0, i);
	Dfs2(1, 0);
	int ans = 0;
	while (m--) {
		int x, y; cin >> x >> y; x ^= ans;
		vis.reset();
		int lca = Lca(x, y);
		while (x != lca && !id[x]) vis[val[x]] = 1, x = fa[x][0];
		while (y != lca && !id[y]) vis[val[y]] = 1, y = fa[y][0];
		if (x != lca) {
			int up = x;
			while (dep[upkey[up]] >= dep[lca]) up = upkey[up];
			if (up != x)
				vis |= b[id[up]][id[x]];
			x = up;
			while (x != lca) vis[val[x]] = 1, x = fa[x][0];
		}
		if (y != lca) {
			int up = y;
			while (dep[upkey[up]] >= dep[lca]) up = upkey[up];
			if (up != y)
				vis |= b[id[up]][id[y]];
			y = up;
			while (y != lca) vis[val[y]] = 1, y = fa[y][0];
		}
		vis[val[lca]] = 1;
		cout << (ans = vis.count()) << "\n";
	}
}
int main() {
	//	freopen("P6177_1.in", "r", stdin);
	//	freopen("out.out", "w", stdout);
	int t = 1;
	for (/*cin >> t*/; t--;)
		Solve();
	return 0;
}

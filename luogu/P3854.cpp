// [TJOI2008] 通讯网破坏
#include <bits/stdc++.h>
using std::cin;
using std::cout;
using std::ios;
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
// #define int ll
// #define double ldb
constexpr int MAXN = 2e4 + 10, MAXM = 1e5 + 10;
int n, m, q;
template<typename Tp, const int pt, const int ed>
class ChainForwardStar {
  public:
	struct Edge {
		int v, nx;
		Tp w;
	} e[ed];
	int h[pt], idx;
	ChainForwardStar() { Clear(); }
	void Clear() { Mem(h, -1), idx = 0; }
	void AddEdge(int u, int v, Tp w = 1) {
		e[idx] = {v, h[u], w};
		h[u] = idx++;
	}
	template<typename Func>
	void ForEach(int u, Func func) const {
		for (int i = h[u]; i != -1; i = e[i].nx)
			func(e[i].v, e[i].w);
	}
};
ChainForwardStar < int, MAXN, MAXM << 1 > C, C1;
std::stack<int> stk;
int dfn[MAXN], low[MAXN], timestamp;
int cnt;
bool cutv[MAXN];
std::vector<int> dcc[MAXN];
int dccid[MAXN];
void Tarjan(int u, int fa) {
	dfn[u] = low[u] = ++timestamp;
	stk.push(u);
	int son = 0;
	C.ForEach(u, [&](int v, int w) {
		if (v == fa) return;
		if (dfn[v] == 0) {
			++son;
			Tarjan(v, u);
			low[u] = std::min(low[u], low[v]);
			if (low[v] >= dfn[u]) {
				if (fa != 0) cutv[u] = true;
				++cnt;
				dcc[cnt].eb(u);
				int x;
				do {
					x = stk.top(); stk.pop();
					dcc[cnt].eb(x);
				} while (x != v);
			}
		}
		else low[u] = std::min(low[u], dfn[v]);
	});
	if (fa == 0 && son == 0) dcc[++cnt].eb(u); // 判断独立点
	if (fa == 0 && son >= 2) cutv[u] = true;
}
int depth[MAXN], fa[MAXN][21];
void Dfs(int u, int f) {
	depth[u] = depth[f] + 1;
	fa[u][0] = f;
	rep(i, 1, 20) fa[u][i] = fa[fa[u][i - 1]][i - 1];
	C1.ForEach(u, [&](int v, int w) {
		if (v == f) return;
		Dfs(v, u);
	});
}
int Lca(int x, int y) {
	if (x == y) return x;
	if (depth[x] < depth[y]) std::swap(x, y);
	pre(s, 20, 0) if (depth[fa[x][s]] >= depth[y]) x = fa[x][s];
	if (x == y) return x;
	pre(s, 20, 0) if (fa[x][s] != fa[y][s]) x = fa[x][s], y = fa[y][s];
	return fa[x][0];
}
int Dis(int x, int y) {
	return depth[x] + depth[y] - (depth[Lca(x, y)] << 1);
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m;
	rep(i, 1, m) {
		int u, v;
		cin >> u >> v;
		C.AddEdge(u, v);
		C.AddEdge(v, u);
	}
	rep(i, 1, n) if (!dfn[i]) Tarjan(i, 0);
	int sum = cnt;
	rep(i, 1, n) if (cutv[i]) dccid[i] = ++sum; // 缩点后割点的新编号,相当于每个割点单独作为一个联通块
	rep(i, 1, cnt) {
		for (auto j : dcc[i]) {
			if (cutv[j]) {
				C1.AddEdge(i, dccid[j]);
				C1.AddEdge(dccid[j], i);
			}
			else dccid[j] = i;
		}
	}
	Dfs(1, 0);
	cin >> q;
	while (q--) {
		int s, t, x;
		cin >> s >> t >> x;
		s = dccid[s], t = dccid[t];
		if (s == t || !cutv[x]) {
			cout << "no\n";
			continue;
		}
		x = dccid[x];
		if (Dis(s, t) == Dis(s, x) + Dis(x, t)) cout << "yes\n";
		else cout << "no\n";
	}
	return 0;
}
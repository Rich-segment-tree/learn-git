//[JLOI2009] 二叉树问题
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ull = unsigned long long;
using uint = unsigned int;
using db = double;
using ldb = long double;
using str = std::string;
using pii = std::pair<int, int>;
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(int i = (a); i >= (b); --i)
#define mp make_pair
#define popb pop_back
#define popf pop_front
#define pushb push_back
#define pushf push_front
#define ft first
#define sd second
#define Mem(a, b) memset(a, b, sizeof a)
#define Debug(x) cerr << #x << '=' << x << ' '
#define File(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
//#define int ll
//#define double ldb
const int N = 110;
int n;
template<typename Type_, const int num_point, const int num_edge, const int flag>
class ChainForwardStar {
  public:
	struct Edge {
		int v, nxt;
		Type_ w;
	} e[num_edge * flag];
	int head[num_point], idx;
	ChainForwardStar() { Clear(); }
	void Clear() { Mem(head, -1), idx = 0; }
	void AddEdge(int u, int v, Type_ w = 1) {
		e[++idx] = {v, head[u], w};
		head[u] = idx;
	}
};
ChainForwardStar<int, N, N, 2> C;
int depth[N], fa[N][22];
void Dfs(int u, int f) {
	depth[u] = depth[f] + 1;
	fa[u][0] = f;
	rep(i, 1, 20) {
		fa[u][i] = fa[fa[u][i - 1]][i - 1];
	}
	for (int i = C.head[u]; i != -1; i = C.e[i].nxt) {
		int v = C.e[i].v;
		if (v == f)
			continue;
		Dfs(v, u);
	}
}
int Lca(int x, int y) {
	if (x == y)
		return x;
	if (depth[x] <= depth[y])
		swap(x, y);
	pre(s, 20, 0) {
		if (depth[fa[x][s]] >= depth[y])
			x = fa[x][s];
	}
	if (x == y)
		return x;
	pre(s, 20, 0) {
		if (fa[x][s] != fa[y][s]) {
			x = fa[x][s];
			y = fa[y][s];
		}
	}
	return fa[x][0];
}
int deep, wide;
int dep[N];
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0), std::cout.tie(0);
	cin >> n;
	rep(i, 1, n - 1) {
		int x, y;
		cin >> x >> y;
		C.AddEdge(x, y);
		C.AddEdge(y, x);
	}
	Dfs(1, 0);
	rep(i, 1, n) {
		deep = max(deep, depth[i]);
		++dep[depth[i]];
	}
	rep(i, 1, deep) {
		wide = max(wide, dep[i]);
	}
	int x, y;
	cin >> x >> y;
	cout << deep << '\n' << wide << '\n' << (depth[x] - depth[Lca(x, y)]) * 2 + depth[y] - depth[Lca(x, y)];
	return 0;
}

//[USACO19DEC] Milk Visits S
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
const int N = 1e5 + 10;
char cow[N];
int n, m;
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
int depth[N], fa[N][22][3];
void Dfs(int u, int f) {
	depth[u] = depth[f] + 1;
	fa[u][0][0] = f;
	fa[u][0][1] = (cow[u] == 'H' || cow[f] == 'H');
	fa[u][0][2] = (cow[u] == 'G' || cow[f] == 'G');
	rep(i, 1, 21) {
		fa[u][i][0] = fa[fa[u][i - 1][0]][i - 1][0];
		fa[u][i][1] = (fa[u][i - 1][1] || fa[fa[u][i - 1][0]][i - 1][1]);
		fa[u][i][2] = (fa[u][i - 1][2] || fa[fa[u][i - 1][0]][i - 1][2]);
	}
	for (int i = C.head[u]; i != -1; i = C.e[i].nxt) {
		int v = C.e[i].v;
		if (v == f)
			continue;
		Dfs(v, u);
	}
}
bool Lca(int x, int y, char kind) {
	int k = (kind == 'H' ? 1 : 2);
	if (x == y) {
		if (cow[x] == kind)
			return true;
		else
			return false;
	}
	if (depth[x] < depth[y])
		swap(x, y);
	pre(s, 21, 0) {
		if (depth[fa[x][s][0]] >= depth[y]) {
			if (fa[x][s][k])
				return true;
			x = fa[x][s][0];
		}
	}
	if (x == y) {
		if (cow[x] == kind)
			return true;
		else
			return false;
	}
	pre(s, 21, 0) {
		if (fa[x][s][0] != fa[y][s][0]) {
			if (fa[x][s][k] || fa[y][s][k])
				return true;
			x = fa[x][s][0];
			y = fa[y][s][0];
		}
	}
	if (fa[x][0][k] || fa[y][0][k])
		return true;
	else
		return false;
}
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0), std::cout.tie(0);
	cin >> n >> m;
	rep(i, 1, n) {
		cin >> cow[i];
	}
	rep(i, 1, n - 1) {
		int x, y;
		cin >> x >> y;
		C.AddEdge(x, y);
		C.AddEdge(y, x);
	}
	Dfs(1, 0);
	while (m--) {
		int x, y;
		char c;
		cin >> x >> y >> c;
		cout << Lca(x, y, c);
	}
	return 0;
}

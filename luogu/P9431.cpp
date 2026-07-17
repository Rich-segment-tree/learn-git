//[NAPC-#1] Stage3 - Jump Refreshers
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
#define Copy(a, b) memcpy(a, b, sizeof b)
#define Debug(x) cerr << #x << '=' << x << ' '
#define File(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
// #define int ll
// #define double ldb
const int MAXN = 3e3 + 5;
int t, id, n, d, c;
struct Point {
	int x, y;
} p[MAXN];
template<typename Tp, const int point, const int edge, const int flag>
class ChainForwardStar {
  public:
	struct Edge {
		int v, nxt;
		Tp w;
	} e[edge * flag];
	int head[point], idx;
	ChainForwardStar() { Clear(); }
	void Clear() { Mem(head, -1), idx = 0; }
	void AddEdge(int u, int v, Tp w = 1) {
		e[++idx] = {v, head[u], w};
		head[u] = idx;
	}
};
ChainForwardStar<int, MAXN, MAXN * MAXN, 1> C, C1;
std::stack<int> stk;
bool instk[MAXN];
int dfn[MAXN], low[MAXN], timestamp;
int scc[MAXN], cnt, size[MAXN];
void Tarjan(int u) {
	dfn[u] = low[u] = ++timestamp;
	stk.push(u);
	instk[u] = true;
	for (int i = C.head[u]; i != -1; i = C.e[i].nxt) {
		int v = C.e[i].v;
		if (dfn[v] == 0) {
			Tarjan(v);
			low[u] = std::min(low[u], low[v]);
		}
		else if (instk[v])
			low[u] = std::min(low[u], dfn[v]);
	}
	if (dfn[u] == low[u]) {
		++cnt;
		while (stk.top() != u) {
			scc[stk.top()] = cnt;
			++size[cnt];
			instk[stk.top()] = false;
			stk.pop();
		}
		scc[stk.top()] = cnt;
		++size[cnt];
		instk[stk.top()] = false;
		stk.pop();
	}
}
int dp[MAXN];
int dfs(int u) {
	if (dp[u]) return dp[u];
	int res = size[u];
	for (int i = C1.head[u]; i != -1; i = C1.e[i].nxt) {
		int v = C1.e[i].v;
		res = std::max(res, size[u] + dfs(v));
	}
	return dp[u] = res;
}
void Init() {
	n = d = c = 0;
	Mem(p, 0);
	C.Clear(), C1.Clear();
	while (!stk.empty()) stk.pop();
	Mem(instk, 0);
	Mem(dfn, 0), Mem(low, 0), timestamp = 0;
	Mem(scc, 0), cnt = 0, Mem(size, 0);
	Mem(dp, 0);
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> t >> id;
	while (t--) {
		Init();
		cin >> n >> d >> c;
		rep(i, 1, n) cin >> p[i].x >> p[i].y;
		rep(i, 1, n) rep(j, 1, n) {
			if (i == j) continue;
			if (abs(p[j].x - p[i].x) + p[j].y - p[i].y <= d)
				C.AddEdge(i, j);
		}
		Tarjan(c);
		rep(u, 1, n) {
			for (int i = C.head[u]; i != -1; i = C.e[i].nxt) {
				int v = C.e[i].v;
				if (scc[u] == scc[v]) continue;
				C1.AddEdge(scc[u], scc[v]);
			}
		}
		cout << dfs(scc[c]) << '\n';
	}
	return 0;
}
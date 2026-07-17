//[Wind Festival] Running In The Sky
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
const int MAXN = 2e5 + 10, MAXM = 5e5 + 10;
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
		e[idx] = {v, head[u], w};
		head[u] = idx++;
	}
};
ChainForwardStar<int, MAXN, MAXM, 1> C, C1;
int n, m, k[MAXN];
std::stack<int> stk;
int dfn[MAXN], low[MAXN], timestamp;
bool instk[MAXN];
int scc[MAXN], cnt, sum[MAXN], maxk[MAXN];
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
	if (low[u] == dfn[u]) {
		++cnt;
		int x;
		do {
			x = stk.top(); stk.pop();
			scc[x] = cnt;
			sum[cnt] += k[x];
			maxk[cnt] = std::max(maxk[cnt], k[x]);
			instk[x] = false;
		} while (x != u);
	}
}
int in[MAXN];
int dp[MAXN][2];
void Topo() {
	std::queue<int> q;
	rep(i, 1, cnt) {
		if (in[i] == 0) q.push(i);
		dp[i][0] = sum[i];
		dp[i][1] = maxk[i];
	}
	while (!q.empty()) {
		int u = q.front(); q.pop();
		for (int i = C1.head[u]; i != -1; i = C1.e[i].nxt) {
			int v = C1.e[i].v;
			--in[v];
			if (in[v] == 0) q.push(v);
			if (dp[v][0] < dp[u][0] + sum[v]) {
				dp[v][0] = dp[u][0] + sum[v];
				dp[v][1] = std::max(dp[u][1], maxk[v]);
			}
			else if (dp[v][0] == dp[u][0] + sum[v])
				dp[v][1] = std::max(dp[u][1], dp[v][1]);
		}
	}
}
int ans = 0;
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m;
	rep(i, 1, n) cin >> k[i];
	rep(i, 1, m) {
		int a, b;
		cin >> a >> b;
		C.AddEdge(a, b);
	}
	rep(i, 1, n) if (dfn[i] == 0) Tarjan(i);
	rep(u, 1, n)
	for (int i = C.head[u]; i != -1; i = C.e[i].nxt) {
		int v = C.e[i].v;
		if (scc[u] != scc[v])
			C1.AddEdge(scc[u], scc[v]), ++in[scc[v]];
	}
	Topo();
	rep(i, 1, cnt) {
		if (dp[i][0] > dp[ans][0]) ans = i;
		else if (dp[i][0] == dp[ans][0] && dp[i][1] > dp[ans][1]) ans = i;
	}
	cout << dp[ans][0] << ' ' << dp[ans][1];
	return 0;
}
//[APIO2009] ���Ӽƻ�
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
const int MAXN = 5e5 + 10, MAXM = 5e5 + 10;
int n, m, a[MAXN];
int s, p;
bool bar[MAXN];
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
int dfn[MAXN], low[MAXN], timestamp;
std::stack<int> stk;
bool instk[MAXN];
int scc[MAXN], cnt, w[MAXN];
bool barr[MAXN]; // scc ���Ƿ��оư�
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
			instk[x] = false;
			w[cnt] += a[x];
			if (bar[x]) barr[cnt] = true;
		} while (x != u);
	}
}
int in[MAXN], dp[MAXN];
int ans;
void Topo() {
	std::queue<int> q;
	q.push(scc[s]);
	dp[scc[s]] = w[scc[s]];
	while (!q.empty()) {
		int u = q.front(); q.pop();
		for (int i = C1.head[u]; i != -1; i = C1.e[i].nxt) {
			int v = C1.e[i].v;
			dp[v] = std::max(dp[v], dp[u] + w[v]);
			--in[v];
			if (in[v] == 0) q.push(v);
		}
	}
	rep(i, 1, cnt) if (barr[i]) ans = std::max(ans, dp[i]);
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m;
	rep(i, 1, m) {
		int u, v;
		cin >> u >> v;
		C.AddEdge(u, v);
	}
	rep(i, 1, n) cin >> a[i];
	cin >> s >> p;
	rep(i, 1, p) {
		int x; cin >> x;
		bar[x] = true;
	}
	Tarjan(s);
	rep(u, 1, n) {
		if (dfn[u] == 0) continue;
		for (int i = C.head[u]; i != -1; i = C.e[i].nxt) {
			int v = C.e[i].v;
			if (scc[u] == scc[v]) continue;
			C1.AddEdge(scc[u], scc[v]);
			++in[scc[v]];
		}
	}
	Topo();
	cout << ans;
	return 0;
}
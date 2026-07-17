//[JSOI2010] ��ͨ��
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
const int MAXN = 2e3 + 10;
int n;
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
ChainForwardStar<int, MAXN, MAXN * MAXN, 1> C, C1;
int dfn[MAXN], low[MAXN], timestamp;
std::stack<int> stk;
bool instk[MAXN];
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
		int x;
		do {
			x = stk.top(); stk.pop();
			scc[x] = cnt;
			++size[cnt];
			instk[x] = false;
		} while (x != u);
	}
}
std::bitset<MAXN> arri[MAXN];
int in[MAXN];
void Topo() {
	std::queue<int> q;
	rep(i, 1, cnt) if (in[i] == 0) q.push(i);
	rep(i, 1, cnt) arri[i][i] = true;
	while (!q.empty()) {
		int u = q.front(); q.pop();
		for (int i = C1.head[u]; i != -1; i = C1.e[i].nxt) {
			int v = C1.e[i].v;
			arri[v] |= arri[u];
			--in[v];
			if (in[v] == 0) q.push(v);
		}
	}
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n;
	rep(i, 1, n) {
		rep(j, 1, n) {
			char ch;
			cin >> ch;
			if (ch == '1') C.AddEdge(i, j);
		}
	}
	rep(i, 1, n) if (dfn[i] == 0) Tarjan(i);
	rep(u, 1, n) {
		for (int i = C.head[u]; i != -1; i = C.e[i].nxt) {
			int v = C.e[i].v;
			if (scc[u] == scc[v]) continue;
			C1.AddEdge(scc[v], scc[u]);
			in[scc[u]]++;
		}
	}
	Topo();
	int ans = 0;
	rep(i, 1, cnt) rep(j, 1, cnt)
	if (arri[i][j])
		ans += size[i] * size[j];
	cout << ans;
	return 0;
}
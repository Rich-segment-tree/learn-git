//[CSP-J 2023] ���ΰ�ʿ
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
#define int ll
// #define double ldb
const int MAXN = 1e4 + 10, MAXM = 2e4 + 10, MAXK = 110;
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
ChainForwardStar<int, MAXN, MAXM, 1> C;
ll dp[MAXN][MAXK];
bool vis[MAXN][MAXK];
int n, m, k;
struct Node {
	ll name, dis;
	bool operator < (const Node &x) const {
		return x.dis < dis;
	}
};
void dijkstra(int s) {
	Mem(dp, 0x3f);
	std::priority_queue<Node> q;
	dp[s][0] = 0;
	q.push({s, 0});
	while (!q.empty()) {
		int u = q.top().name, p = q.top().dis;
		q.pop();
		if (vis[u][p % k]) continue;
		vis[u][p % k] = true;
		for (int i = C.head[u]; i != -1; i = C.e[i].nxt) {
			int v = C.e[i].v, a = C.e[i].w, t;
			if (p >= a) t = p + 1;
			else t = ((a - p - 1 + k) / k) * k + p + 1;
			if (dp[v][t % k] > t) {
				dp[v][t % k] = t;
				q.push({v, t});
			}
		}
	}
}
signed main() {
	ios::sync_with_stdio(false), cin.tie(nullptr);
	cin >> n >> m >> k;
	rep(i, 1, m) {
		int u, v, a;
		cin >> u >> v >> a;
		C.AddEdge(u, v, a);
	}
	dijkstra(1);
	cout << (vis[n][0] ? dp[n][0] : -1);
	return 0;
}
//[HAOI2009] ëë��
#include <bits/stdc++.h>
using std::cin;
using std::cout;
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
const int MAXN = 3e5 + 10;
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
ChainForwardStar<int, MAXN, MAXN, 2> C;
int dp[MAXN], son[MAXN];
int ans = INT_MIN;
void Dfs(int u, int f) {
	int mx0 = 0, mx1 = 0;
	for (int i = C.head[u]; i != -1; i = C.e[i].nxt) {
		int v = C.e[i].v;
		if (v == f) continue;
		Dfs(v, u);
		dp[u] = std::max(dp[u], dp[v]);
		if (dp[v] > mx0) mx1 = mx0, mx0 = dp[v];
		else if (dp[v] > mx1) mx1 = dp[v];
		++son[u];
	}
	dp[u] += std::max(0, son[u] - 1) + 1;
	ans = std::max(ans, mx0 + mx1 + 1 + std::max(0, son[u] - 1 - (f == 0)));
}
int n, m;
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0), std::cout.tie(0);
	cin >> n >> m;
	rep(i, 1, m) {
		int x, y;
		cin >> x >> y;
		C.AddEdge(x, y);
		C.AddEdge(y, x);
	}
	Dfs(1, 0);
	cout << ans;
	return 0;
}
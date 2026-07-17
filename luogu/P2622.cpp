//�ص����� II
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
inline ll Bin(int x) { return 1ll << x; }
template<typename Tp> inline Tp SetBit(Tp x, int i) { return x | (Bin(i)); }
template<typename Tp> inline Tp ClearBit(Tp x, int i) { return x & (~Bin(i)); }
const int MAXN = 11, MAXM = 110;
int n, m;
int a[MAXM][MAXN];
int dp[1 << MAXN];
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
ChainForwardStar < int, 1 << MAXN, (1 << MAXN) * MAXM, 1 > C;
bool vis[1 << MAXN];
void bfs(int s) {
	std::queue<int> q;
	q.push(s);
	while (!q.empty()) {
		int u = q.front();
		q.pop();
		for (int i = C.head[u]; i != -1; i = C.e[i].nxt) {
			int v = C.e[i].v;
			if (dp[u] + 1 < dp[v]) {
				dp[v] = dp[u] + 1;
				q.push(v);
			}
		}
	}
}
int main() {
	ios::sync_with_stdio(false), cin.tie(nullptr);
	cin >> n >> m;
	rep(i, 1, m) rep(j, 1, n)
	cin >> a[i][j];
	Mem(dp, 0x3f);
	dp[(1 << n) - 1] = 0;
	rep(i, 0, (1 << n) - 1) {
		rep(j, 1, m) {
			int tmp = i;
			rep(k, 1, n) {
				if (a[j][k] == 1)
					tmp = ClearBit(tmp, k - 1);
				if (a[j][k] == -1)
					tmp = SetBit(tmp, k - 1);
			}
			if (i != tmp)
				C.AddEdge(i, tmp);
		}
	}
	bfs((1 << n) - 1);
	cout << (dp[0] == 1061109567 ? -1 : dp[0]);
	return 0;
}
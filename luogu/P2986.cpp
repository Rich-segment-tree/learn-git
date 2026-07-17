//[USACO10MAR] Great Cow Gathering G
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
const int MAXN = 1e5 + 10;
template<typename Tp, const int point, const int edge, const int flag>
class ChainForwardStar {
  public:
	struct Edge {
		int v, nxt; // �յ㣬��һ���ߵı��
		Tp w; // Ȩֵ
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
int n, c[MAXN];
int size[MAXN]; // �������ж���ţ
ll dp1[MAXN], dp2[MAXN], ans = LLONG_MAX;
void Dfs1(int u, int f) {
	size[u] += c[u];
	for (int i = C.head[u]; i != -1; i = C.e[i].nxt) {
		int v = C.e[i].v, w = C.e[i].w;
		if (v == f) continue;
		Dfs1(v, u);
		size[u] += size[v];
		dp1[u] += dp1[v] + 1ll * size[v] * w;
	}
}
void Dfs2(int u, int f) {
	for (int i = C.head[u]; i != -1; i = C.e[i].nxt) {
		int v = C.e[i].v, w = C.e[i].w;
		if (v == f) continue;
		dp2[v] = dp1[u] - (dp1[v] + 1ll * size[v] * w) + dp2[u] + 1ll * (size[1] - size[v]) * w;
		// u ���� v �����	�� u �Ĵ���	 ����ţ�� u �ƶ��� v �������� v �����ϵĽڵ�
		Dfs2(v, u);
	}
}
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0), std::cout.tie(0);
	cin >> n;
	rep(i, 1, n) cin >> c[i];
	rep(i, 1, n - 1) {
		int a, b, c;
		cin >> a >> b >> c;
		C.AddEdge(a, b, c);
		C.AddEdge(b, a, c);
	}
	Dfs1(1, 0);
	Dfs2(1, 0);
	rep(i, 1, n)
	ans = std::min(ans, dp1[i] + dp2[i]);
	cout << ans;
	return 0;
}
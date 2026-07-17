//[GESP202403 七级] 交流问题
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
#define int ll
// #define double ldb
const int MAXN = 1e5 + 10, MAXM = 2e5 + 10;
int n, m;
template<typename Tp, const int pt, const int ed>
class ChainForwardStar {
  public:
	struct Edge {
		int v, nx;
		Tp w;
	} e[ed];
	int h[pt], idx;
	ChainForwardStar() { Clear(); }
	void Clear() { Mem(h, -1), idx = 0; }
	void AddEdge(int u, int v, Tp w = 1) {
		e[idx] = {v, h[u], w};
		h[u] = idx++;
	}
	template<typename Func>
	void ForEach(int u, Func func) const {
		for (int i = h[u]; i != -1; i = e[i].nx)
			func(e[i].v, e[i].w);
	}
};
ChainForwardStar < int, MAXN, MAXM << 1 > C;
bool vis[MAXN];
int s1, s2;
void Dfs(int u, int &s1, int &s2, bool color) {
	vis[u] = true;
	if (color) ++s1;
	else ++s2;
	for (int i = C.h[u]; i != -1; i = C.e[i].nx) {
		int v = C.e[i].v;
		if (!vis[v])
			Dfs(v, s1, s2, !color);
	}
}
signed main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m;
	rep(i, 1, m) {
		int u, v;
		cin >> u >> v;
		C.AddEdge(u, v);
		C.AddEdge(v, u);
	}
	rep(i, 1, n) {
		if (!vis[i]) {
			int ss1 = 0, ss2 = 0;
			Dfs(i, ss1, ss2, true);
			s1 += std::min(ss1, ss2);
			s2 += std::max(ss1, ss2);
		}
	}
	cout << s1 << ' ' << s2;
	return 0;
}
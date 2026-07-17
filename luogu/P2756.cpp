//飞行员配对方案问题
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
const int MAXN = 110, MAXM = 110;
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
ChainForwardStar<int, MAXN, MAXM * MAXN * 2> C;
int marry[MAXN];
bool vis[MAXN];
int ans;
bool Dfs(int u) {
	for (int i = C.h[u]; i != -1; i = C.e[i].nx) {
		int v = C.e[i].v;
		if (vis[v]) continue;
		vis[v] = true;
		if (marry[v] == 0 || Dfs(marry[v])) {
			marry[v] = u;
			return true;
		}
	}
	return false;
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> m >> n;
	while (true) {
		int u, v;
		cin >> u >> v;
		if (u == -1 && v == -1) break;
		C.AddEdge(u, v);
		C.AddEdge(v, u);
	}
	rep(i, 1, m) {
		Mem(vis, 0);
		if (Dfs(i)) ++ans;
	}
	cout << ans << '\n';
	rep(i, m + 1, n) {
		if (marry[i])
			cout << i << ' ' << marry[i] << '\n';
	}
	return 0;
}
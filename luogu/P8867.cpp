//[NOIP2022] 建造军营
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
const int MAXN = 5e5 + 10, MAXM = 1e6 + 10;
const ll p = 1e9 + 7;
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
ll Qpow(ll a, ll b) {
	ll res = 1; a %= p;
	for (; b; a = a * a % p, b >>= 1)
		if (b & 1) res = res * a % p;
	return res;
}
ChainForwardStar < int, MAXN, MAXM << 1 > C, C1;
std::stack<int> stk;
int dfn[MAXN], low[MAXN], timestamp;
int bcc[MAXN], cnt, sz[MAXN], sze[MAXN];
void Tarjan(int u, int fae) {
	dfn[u] = low[u] = ++timestamp;
	stk.push(u);
	for (int i = C.h[u]; i != -1; i = C.e[i].nx) {
		int v = C.e[i].v;
		if (dfn[v] == 0) {
			Tarjan(v, i);
			low[u] = std::min(low[u], low[v]);
		}
		else if (i != (fae ^ 1))
			low[u] = std::min(low[u], dfn[v]);
	}
	if (low[u] == dfn[u]) {
		++cnt;
		int x;
		do {
			x = stk.top(); stk.pop();
			bcc[x] = cnt;
			++sz[cnt];
		} while (x != u);
	}
}
ll dp[MAXN][2];
ll ans;
void Dfs(int u, int fa) {
	C1.ForEach(u, [&](int v, int w) {
		if (v == fa) return;
		Dfs(v, u);
		sze[u] += sze[v] + 1;
	});
}
void Dp(int u, int fa) {
	C1.ForEach(u, [&](int v, int w) {
		if (v == fa) return;
		Dp(v, u);
		dp[u][1] = dp[u][1] * (dp[v][1] + dp[v][0] * 2 % p) % p + dp[u][0] * dp[v][1] % p;
		dp[u][1] %= p;
		dp[u][0] = dp[u][0] * dp[v][0] % p * 2 % p;
	});
	if (u == 1) (ans += dp[u][1]) %= p;
	else (ans += dp[u][1] * Qpow(2, sze[1] - sze[u] - 1) % p) %= p;
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m;
	rep(i, 1, m) {
		int u, v;
		cin >> u >> v;
		C.AddEdge(u, v);
		C.AddEdge(v, u);
	}
	Tarjan(1, -1);
	rep(u, 1, n) {
		C.ForEach(u, [&](int v, int w) {
			if (bcc[u] == bcc[v]) ++sze[bcc[u]];
			else C1.AddEdge(bcc[u], bcc[v]);
		});
	}
	rep(i, 1, cnt) {
		sze[i] >>= 1;
		dp[i][0] = Qpow(2, sze[i]);
		dp[i][1] = (Qpow(2, sz[i]) - 1 + p) % p * Qpow(2, sze[i]) % p;
	}
	Dfs(1, 0); Dp(1, 0);
	cout << ans;
	return 0;
}

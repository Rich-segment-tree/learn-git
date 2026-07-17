// [ICPC 2025 NAC] Circle of Leaf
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
#define tplTp template<typename Tp>
#define il inline
#define cil constexpr inline
// #define int ll
// #define double ldb
const int MAXN = 2e5 + 10;
int n;
template<typename Tp>
class AdjacencyList {
  public:
	struct Edge {
		int v;
		Tp w;
		Edge(int v_, Tp w_) : v(v_), w(w_) {}
		bool operator == (const Edge &oth) const {
			return v == oth.v && w == oth.w;
		}
	};
	std::vector<std::vector<Edge> > e;
	AdjacencyList(int pt = 0) { e.resize(pt); }
	void ResizePoint(int pt) { if (pt >= e.size()) e.resize(pt + 1); }
	void Clear() { e.clear(); }
	int Degree(int u) { return e[u].size(); }
	void AddEdge(int u, int v, Tp w = 1) {
		if (u >= e.size()) e.resize(u + 1);
		if (v >= e.size()) e.resize(v + 1);
		e[u].emplace_back(v, w);
	}
	void AddEdgeUndirected(int u, int v, Tp w = 1) {
		AddEdge(u, v, w); AddEdge(v, u, w);
	}
	void DelEdge(int u, int v, Tp w = 1) {
		auto it = std::find(e[u].begin(), e[u].end(), Edge(v, w));
		if (it == e[u].end()) return;
		e[u].erase(it);
	}
	void DelEdgeUndirected(int u, int v, Tp w = 1) {
		DelEdge(u, v, w); DelEdge(v, u, w);
	}
	template<typename Func>
	void ForEach(int u, Func func) const {
		for (auto i : e[u])
			func(i.v, i.w);
	}
};
AdjacencyList<int> C;
class LL {
	using ll = long long;
  private:
	ll val;
	static ll p;
	ll Mod(ll x) const { x %= p; return x < 0 ? x + p : x; }
	ll Qpow(ll a, ll b) const {
		ll res = 1;
		a = Mod(a);
		for (; b; a = Mod(a * a), b >>= 1)
			if (b & 1) res = Mod(res * a);
		return res;
	}
	ll Inv(ll a) const { return Qpow(a, p - 2); }

  public:
	static void SetMod(ll prime) { p = prime; }
	LL(const LL &x) { val = x.val; }
	LL(ll x = 0) { val = Mod(x); }
	LL(int x) { val = Mod(x); }

	operator ll() const { return val; }

	LL &operator = (const LL &x) { if (this != &x) val = x.val; return *this; }
	LL &operator = (ll x) { val = Mod(x); return *this; }
	LL &operator = (int x) { val = Mod(x); return *this; }

	LL operator + (const LL &x) const { return LL(val + x.val); }
	LL operator - (const LL &x) const { return LL(val - x.val); }
	LL operator * (const LL &x) const { return LL(val * x.val); }
	LL operator / (const LL &x) const { return LL(val * Inv(x.val)); }

	LL &operator += (const LL &x) { val = Mod(val + x.val); return *this; }
	LL &operator -= (const LL &x) { val = Mod(val - x.val); return *this; }
	LL &operator *= (const LL &x) { val = Mod(val * x.val); return *this; }
	LL &operator /= (const LL &x) { val = Mod(val * Inv(x.val)); return *this; }

	LL &operator ++ () { val = Mod(val + 1); return *this; }
	LL operator ++ (int) { LL tmp = *this; ++*this; return tmp; }
	LL &operator -- () { val = Mod(val - 1); return *this; }
	LL operator -- (int) { LL tmp = *this; --*this; return tmp; }

	friend LL operator + (ll x, const LL& y) { return LL(x) + y; }
	friend LL operator - (ll x, const LL& y) { return LL(x) - y; }
	friend LL operator * (ll x, const LL& y) { return LL(x) * y; }
	friend LL operator / (ll x, const LL& y) { return LL(x) / y; }

	bool operator == (const LL &x) const { return val == x.val; }
	bool operator != (const LL &x) const { return val != x.val; }
	bool operator < (const LL &x) const { return val < x.val; }
	bool operator <= (const LL &x) const { return val <= x.val; }
	bool operator > (const LL &x) const { return val > x.val; }
	bool operator >= (const LL &x) const { return val >= x.val; }

	friend std::istream &operator >> (std::istream &is, LL &x) {
		ll tmp; is >> tmp;
		x.val = x.Mod(tmp);
		return is;
	}
	friend std::ostream &operator << (std::ostream &os, LL &x) {
		os << x.val;
		return os;
	}
};
ll LL::p = (ll)(998244353);
LL dp[MAXN][2];
void Dfs(int u, int fa) {
	if (u == 1) dp[u][1] = 1;
	else if (C.Degree(u) == 1) dp[u][0] = dp[u][1] = 1;
	else dp[u][0] = 1;
	C.ForEach(u, [&](int v, int w) {
		if (v == fa) return;
		Dfs(v, u);
		dp[u][1] = dp[u][1] * (dp[v][0] + dp[v][1]) + dp[u][0] * dp[v][1];
		dp[u][0] = dp[u][0] * (dp[v][0] + dp[v][1]);
	});
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n;
	rep(i, 1, n - 1) {
		int u, v;
		cin >> u >> v;
		C.AddEdgeUndirected(u, v);
	}
	Dfs(1, 0);
	cout << dp[1][1];
	return 0;
}
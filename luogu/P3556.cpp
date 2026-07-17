//[POI 2013] MOR-Tales of seafaring
#include <bits/stdc++.h>
using std::cin;
using std::cout;
using std::max;
using std::min;
using std::swap;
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
#define Mem(a, b) std::memset(a, b, sizeof a)
#define Copy(a, b) memcpy(a, b, sizeof b)
#define Debug(x) std::cerr << #x << '=' << x << ' '
#define File(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
#define tplTp template<typename Tp>
#define tplTpArgs template<typename Tp, typename Args>
#define il inline
#define cil constexpr inline
tplTpArgs il void Max(Tp &x, Args y) { if (x < y) x = y; }
tplTpArgs il void Min(Tp &x, Args y) { if (x > y) x = y; }
const ll P = 1e9 + 7;
tplTpArgs il void ModAdd(Tp &x, Args y) { x += y; if (x >= P) x -= P; if (x < 0) x += P; }
tplTpArgs il void ModSub(Tp &x, Args y) { x -= y; if (x < 0) x += P; }
tplTpArgs il void ModMul(Tp &x, Args y) { (x *= y) %= P; if (x < 0) x += P; }
// #define int ll
// #define double ldb
tplTp class ChainForwardStar {
  public:
	struct Edge {
		int v, nx;
		Tp w;
		Edge(int v_, int nx_, Tp w_): v(v_), nx(nx_), w(w_) {}
	};
	std::vector<int> h;
	std::vector<Edge> e;

	ChainForwardStar(int pt = 0, int ed = 0) { h.resize(pt, -1); e.reserve(ed); }
	void ResizePoint(int pt) { if (pt >= h.size()) h.resize(pt + 1, -1); }
	void ResizeEdge(int ed) { e.reserve(ed); }
	void Clear() { e.clear(); std::fill(h.begin(), h.end(), -1); }
	void AddEdge(int u, int v, Tp w = 1) {
		if (u >= h.size()) h.resize(u + 1, -1);
		if (v >= h.size()) h.resize(v + 1, -1);
		e.emplace_back(v, h[u], w); h[u] = e.size() - 1;
	}
	void AddEdgeUndirected(int u, int v, Tp w = 1) {
		AddEdge(u, v, w); AddEdge(v, u, w);
	}
	template<typename Func>
	void ForEach(int u, Func func) const {
		for (int i = h[u]; i != -1; i = e[i].nx)
			func(e[i].v, e[i].w);
	}
};
const int MAXN = 5010, MAXQ = 1e6 + 10;
ChainForwardStar<int> C(MAXN, MAXN << 1);
int n, m, q;
struct Que {
	int s, t, d, id;
} ask[MAXQ];
bool ans[MAXQ];
int dis[MAXN][2];
// dis[x][0] 表示偶数长度最短
// dis[x][1] 表示奇数长度最
struct Node {
	int name, dis;
};
void Bfs(int s) {
	std::queue<Node> q;
	Mem(dis, 0x3f);
	dis[s][0] = 0;
	q.push({s, 0});
	while (!q.empty()) {
		int u = q.front().name, k = q.front().dis;
		q.pop();
		for (int i = C.h[u]; i != -1; i = C.e[i].nx) {
			int v = C.e[i].v;
			if (dis[v][k ^ 1] == 0x3f3f3f3f) {
				dis[v][k ^ 1] = dis[u][k] + 1;
				q.push({v, k ^ 1});
			}
		}
	}
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m >> q;
	rep(i, 1, m) {
		int u, v;
		cin >> u >> v;
		C.AddEdgeUndirected(u, v);
	}
	rep(i, 1, q) {
		int s, t, d;
		cin >> s >> t >> d;
		ask[i] = {s, t, d, i};
	}
	std::sort(ask + 1, ask + q + 1, [&](Que & x, Que & y) {
		return x.s < y.s;
	});
	// rep(i, 1, q) {
	//	std::cerr << ask[i].s << ' ' << ask[i].t << ' ' << ask[i].d << ' ' << ask[i].id << '\n';
	// }
	rep(i, 1, q) {
		int j = i;
		while (j <= q && ask[j + 1].s == ask[i].s) ++j;
		int s = ask[i].s;
		Bfs(s);
		rep(case_, i, j) {
			int t = ask[case_].t, d = ask[case_].d, id = ask[case_].id;
			if (dis[t][d & 1] == 0x3f3f3f3f) continue;
			if (dis[t][d & 1] > d) continue;
			if (d == 0 && s != t) continue;
			if (C.h[s] == -1 && d != 0) continue;
			ans[id] = 1;
		}
		i = j;
	}
	rep(i, 1, q) cout << (ans[i] ? "TAK\n" : "NIE\n");
	return 0;
}
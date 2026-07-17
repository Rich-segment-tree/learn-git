//[SHOI2012] 回家的路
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
const int MAXN = 2e4 + 10, MAXM = 2e5 + 10;
int n, m, s, t;
template<typename Tp>
class ChainForwardStar {
  public:
	struct Edge {
		int v, nx;
		Tp w;
		Edge(int v_, int nx_, Tp w_): v(v_), nx(nx_), w(w_) {}
	};
	std::vector<int> h;
	std::vector<Edge> e;

	ChainForwardStar(int pt = 0, int ed = 0) { h.resize(pt, -1); e.reserve(ed); }
	void ResizePoint(int pt) { if (pt > h.size()) h.resize(pt, -1); }
	void ResizeEdge(int ed) { e.reserve(ed); }
	void Clear() { e.clear(); std::fill(h.begin(), h.end(), -1); }
	void AddEdge(int u, int v, Tp w = 1) {
		if (u >= h.size()) h.resize(u + 1, -1);
		if (v >= h.size()) h.resize(v + 1, -1);
		e.eb(v, h[u], w); h[u] = e.size() - 1;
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
ChainForwardStar<int> C(MAXM / 10, MAXM);
struct Point {
	int x, y, id;
} p[MAXM];
int dis[MAXM];
bool vis[MAXM];
struct Node {
	int name, dis;
	bool operator < (const Node &b) const {
		return b.dis < dis;
	}
};
void Dijkstra(int s) {
	Mem(dis, 0x3f);
	Mem(vis, 0);
	dis[s] = 0;
	std::priority_queue<Node> q;
	q.push({s, 0});
	while (!q.empty()) {
		int u = q.top().name; q.pop();
		if (vis[u]) continue;
		vis[u] = true;
		C.ForEach(u, [&](int v, int w) {
			if (dis[u] + w < dis[v]) {
				dis[v] = dis[u] + w;
				if (!vis[v])
					q.push({v, dis[v]});
			}
		});
	}
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m;
	n = m + 2; s = m + 1; t = m + 2;
	rep(i, 1, n) {
		cin >> p[i].x >> p[i].y;
		p[i].id = i;
	}
	std::sort(p + 1, p + n + 1, [&](Point a, Point b) {
		return a.x == b.x ? a.y < b.y : a.x < b.x;
	});
	rep(i, 1, n - 1) {
		if (p[i].x == p[i + 1].x)
			C.AddEdgeUndirected(p[i].id, p[i + 1].id, (p[i + 1].y - p[i].y) * 2);
	}
	std::sort(p + 1, p + n + 1, [&](Point a, Point b) {
		return a.y == b.y ? a.x < b.x : a.y < b.y;
	});
	rep(i, 1, n - 1) {
		if (p[i].y == p[i + 1].y)
			C.AddEdgeUndirected(p[i].id + n, p[i + 1].id + n, (p[i + 1].x - p[i].x) * 2);
	}
	rep(i, 1, n - 2) {
		C.AddEdgeUndirected(i, i + n, 1);
	}
	C.AddEdgeUndirected(s, s + n, 0);
	C.AddEdgeUndirected(t, t + n, 0);
	Dijkstra(s);
	cout << (dis[t] == 0x3f3f3f3f ? -1 : dis[t]);
	return 0;
}
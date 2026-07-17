//С K ��ũ��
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
const int MAXN = 5e3 + 100, MAXM = 5e3 + 100;
int n, m;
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
ChainForwardStar<int, MAXN, MAXM, 2> C;
ll dis[MAXN], cnt[MAXN];
bool inque[MAXN];
bool Spfa(int s) {
	Mem(dis, 0x3f);
	Mem(cnt, 0);
	Mem(inque, 0);
	std::queue<int> q;
	q.push(s);
	dis[s] = 0;
	inque[s] = true;
	while (!q.empty()) {
		int u = q.front();
		q.pop();
		inque[u] = false;
		for (int i = C.head[u]; i != -1; i = C.e[i].nxt) {
			int v = C.e[i].v, w = C.e[i].w;
			if (dis[v] > dis[u] + w) {
				dis[v] = dis[u] + w;
				if (inque[v]) continue;
				inque[v] = true;
				q.push(v);
				++cnt[v];
				if (cnt[v] >= n) return true;
			}
		}
	}
	return false;
}
int main() {
	ios::sync_with_stdio(false), cin.tie(nullptr);
	cin >> n >> m;
	rep(i, 1, m) {
		int opt, a, b, c;
		cin >> opt >> a >> b;
		if (opt == 1) {
			cin >> c;
			C.AddEdge(b, a, -c);
		}
		if (opt == 2) {
			cin >> c;
			C.AddEdge(a, b, c);
		}
		if (opt == 3) {
			C.AddEdge(b, a, 0);
			C.AddEdge(a, b, 0);
		}
	}
	rep(i, 1, n) C.AddEdge(0, i, 0);
	cout << (Spfa(0) ? "No" : "Yes");
	return 0;
}
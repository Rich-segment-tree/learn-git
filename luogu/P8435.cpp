//��ģ�塿��˫��ͨ����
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
const int MAXN = 5e5 + 10, MAXM = 2e6 + 10;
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
std::stack<int> stk;
int dfn[MAXN], low[MAXN], timestamp;
int dcc[MAXN], cnt, size[MAXN];
bool cutv[MAXN];
std::vector<int> ans[MAXN]; // dcc �еĳ�Ա
int n, m;
void Tarjan(int u, int fa) {
	dfn[u] = low[u] = ++timestamp;
	stk.push(u);
	int son = 0;
	for (int i = C.head[u]; i != -1; i = C.e[i].nxt) {
		int v = C.e[i].v;
		if (v == fa) continue;
		if (dfn[v] == 0) {
			++son;
			Tarjan(v, u);
			low[u] = std::min(low[u], low[v]);
			if (low[v] >= dfn[u]) {
				cutv[u] = true;
				++cnt;
				ans[cnt].pushb(u); // ������ڶ����˫��ͨ����
				int x;
				do {
					x = stk.top();
					stk.pop();
					dcc[x] = cnt;
					++size[cnt];
					ans[cnt].pushb(x);
				} while (x != v);
			}
		}
		else
			low[u] = std::min(low[u], dfn[v]);
	}
	if (fa == 0 && son == 0) ans[++cnt].pushb(u); // �ж϶�����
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
	rep(i, 1, n)
	if (dfn[i] == 0)
		Tarjan(i, 0);
	cout << cnt << '\n';
	rep(i, 1, cnt) {
		cout << ans[i].size() << ' ';
		for (auto j : ans[i])
			cout << j << ' ';
		cout << '\n';
	}
	return 0;
}
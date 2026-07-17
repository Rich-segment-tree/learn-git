//[HNOI2012] �󳡴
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
const int MAXN = 510, MAXM = 510;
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
		e[idx] = {v, head[u], w};
		head[u] = idx++;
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
			if (low[v] >= dfn[u]) { // ע���������ֱ�˫
				if (fa != 0)
					cutv[u] = true;
				++cnt;
				ans[cnt].pb(u); // ������ڶ����˫��ͨ����
				int x;
				do {
					x = stk.top();
					stk.pop();
					// dcc[x] = cnt;
					// ++size[cnt];
					ans[cnt].pb(x);
				} while (x != v);
			}
		}
		else
			low[u] = std::min(low[u], dfn[v]);
	}
	if (fa == 0 && son == 0) ans[++cnt].pb(u); // �ж϶�����
	if (fa == 0 && son >= 2) cutv[u] = true;
}
void Init() {
	C.Clear();
	while (!stk.empty()) stk.pop();
	Mem(dfn, 0), Mem(low, 0), timestamp = 0;
	rep(i, 1, cnt) ans[i].clr();
	Mem(dcc, 0), cnt = 0, Mem(size, 0);
	Mem(cutv, 0);
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	int t = 0;
	while (cin >> m && m) {
		Init(); n = 0;
		rep(i, 1, m) {
			int s, t;
			cin >> s >> t;
			n = std::max(n, std::max(s, t));
			C.AddEdge(s, t);
			C.AddEdge(t, s);
		}
		rep(i, 1, n) if (dfn[i] == 0) Tarjan(i, 0);
		ll ans1 = 0, ans2 = 1;
		rep(i, 1, cnt) {
			int sum = 0;
			for (auto j : ans[i]) sum += cutv[j];
			int tmp = ans[i].size();
			if (sum == 0) ans1 += 2, ans2 *= 1ll * tmp * (tmp - 1) / 2;
			if (sum == 1) ans1 += 1, ans2 *= 1ll * (tmp - 1);
		}
		cout << "Case " << ++t << ": " << ans1 << ' ' << ans2 << '\n';
	}
	return 0;
}
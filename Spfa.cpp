//
#include <bits/stdc++.h>
using std::cin;
using std::cout;
using std::cerr;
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
#define Mem(a, b) memset(a, b, sizeof a)
#define Copy(a, b) memcpy(a, b, sizeof b)
#define Debug(x) std::cerr << #x << '=' << x << ' '
#define File(x) freopen(x".in", "r", stdin), freopen(x".out", "w", stdout)
#define tplTp template<typename Tp>
#define tplTpArgs template<typename Tp, typename Args>
#define il inline
#define cil constexpr inline
tplTpArgs il void Max(Tp &x, Args y) { if (x < y) x = y; }
tplTpArgs il void Min(Tp &x, Args y) { if (x > y) x = y; }
ll P;
tplTpArgs il void ModAdd(Tp &x, Args y) { x += y; if (x >= P) x -= P; if (x < 0) x += P; }
tplTpArgs il void ModSub(Tp &x, Args y) { x -= y; if (x < 0) x += P; }
tplTpArgs il void ModMul(Tp &x, Args y) { (x *= y) %= P; if (x < 0) x += P; }
// #define int ll
// #define double ldb
const int MAXN = 1e4 + 5;
int n, m, s;
std::vector<pii> g[MAXN];
// 初始化答案数组，全部设为无穷大。
// 将源点加入队列，打上在队列的标记，将到起点的答案设为 0。
// 队列非空时，取出队首元素存下后立即取消标记并弹出队首元素，并对其所有出边进行松弛操作。
// 如果松弛成功，并且终点不在队列中，则将终点加入队列并打上在队列的标记。
// 重复步骤 3 和 4，直到队列为空。
int dis[MAXN], viscnt[MAXN];
std::queue<int> q;
bool inque[MAXN];
bool Spfa(int s) { // 返回是否有负环
	for (int i = 1; i <= n; ++i) dis[i] = INT_MAX;
	dis[s] = 0;
	q.push(s);
	inque[s] = 1;
	while (!q.empty()) {
		int u = q.front(); q.pop();
		inque[u] = 0;
		++viscnt[u];
		if (viscnt[u] >= n) return true;
		for (auto tmp : g[u]) {
			int v = tmp.ft, w = tmp.sd;
			if (dis[v] > dis[u] + w) {
				dis[v] = dis[u] + w;
				if (!inque[v]) {
					q.push(v);
					inque[v] = 1;
				}
			}
		}
	}
	return false;
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m >> s;
	for (int i = 1, u, v, w; i <= m; ++i) {
		cin >> u >> v >> w;
		g[u].push_back({v, w});
	}
	Spfa(s);
	for (int i = 1; i <= n; ++i) cout << dis[i] << ' ';
	return 0;
}

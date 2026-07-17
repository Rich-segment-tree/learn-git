// P1196[NOI2002] 银河英雄传说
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
const ll P = 1e9 + 7;
tplTpArgs il void ModAdd(Tp &x, Args y) { x += y; if (x >= P) x -= P; if (x < 0) x += P; }
tplTpArgs il void ModSub(Tp &x, Args y) { x -= y; if (x < 0) x += P; }
tplTpArgs il void ModMul(Tp &x, Args y) { (x *= y) %= P; if (x < 0) x += P; }
// #define int ll
// #define double ldb
const int MAXN = 3e4 + 10;
int t;
int fa[MAXN], sz[MAXN];
int dis[MAXN];
int Find(int x) {
	if (fa[x] == x) return x;
	int k = fa[x];
	fa[x] = Find(fa[x]);
	dis[x] += dis[k];
	sz[x] = sz[fa[x]];
	return fa[x];
}
void Merge(int x, int y) {
	int dx = Find(x), dy = Find(y);
	if (dx == dy) return;
	fa[dy] = dx;
	dis[dy] += sz[dx];
	sz[dx] += sz[dy];
	sz[dy] = sz[dx];
}
int Ask(int x, int y) {
	int dx = Find(x), dy = Find(y);
	if (dx != dy) return -1;
	return abs(dis[x] - dis[y]) - 1;
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	rep(i, 1, 3e4) fa[i] = i, sz[i] = 1;
	cin >> t;
	while (t--) {
		char c;
		int i, j;
		cin >> c >> i >> j;
		if (c == 'M') Merge(i, j);
		else cout << Ask(i, j) << '\n';
	}
	return 0;
}
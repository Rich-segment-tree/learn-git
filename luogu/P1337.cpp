//[JSOI2004] 平衡点 / 吊打XXX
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
const ll p = 1e9 + 7;
tplTpArgs il void ModAdd(Tp &x, Args y) { x += y; if (x > p) x -= p; }
tplTpArgs il void ModSub(Tp &x, Args y) { x -= y; if (x < 0) x += p; }
tplTpArgs il void ModMul(Tp &x, Args y) { (x *= y) %= p; if (x < 0) x += p; }
// #define int ll
// #define double ldb
const int MAXN = 1e3 + 10;
struct Node {
	db x, y, w;
} ob[MAXN];
int n;
db ansx, ansy, answ;
db Energy(db x, db y) {
	db res = 0;
	rep(i, 1, n) {
		db dx = x - ob[i].x;
		db dy = y - ob[i].y;
		res += sqrt(dx * dx + dy * dy) * ob[i].w;
	}
	return res;
}
const db T0 = 3000;
const db D = 0.996;
const db Tend = 1e-15;
void SA() { // 模拟退火
	db T = T0;
	while (T > Tend) {
		db nxx = ansx + (rand() + rand() - RAND_MAX) * T;
		db nxy = ansy + (rand() + rand() - RAND_MAX) * T;
		db delta = Energy(nxx, nxy) - Energy(ansx, ansy);
		if (delta < 0) ansx = nxx, ansy = nxy;
		else if (exp(-delta / T) * RAND_MAX > rand()) ansx = nxx, ansy = nxy;
		T *= D;
	}
}
int main() {
	srand(time(0));
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n;
	rep(i, 1, n) {
		cin >> ob[i].x >> ob[i].y >> ob[i].w;
		ansx += ob[i].x;
		ansy += ob[i].y;
	}
	ansx /= n, ansy /= n; // 随便选个初始位置，这里选的是平均
	answ = Energy(ansx, ansy);
	SA(), SA(), SA();
	cout << std::fixed << std::setprecision(3) << ansx << ' ' << ansy;
	return 0;
}
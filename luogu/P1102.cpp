//A-B 数对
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
const int MAXN = 2e5 + 10;
int n, c;
int a[MAXN];
ll ans;
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> c;
	rep(i, 1, n) cin >> a[i];
	std::sort(a + 1, a + n + 1);
	int r1 = 1, r2 = 1;
	rep(l, 1, n) {
		while (r1 <= n && a[r1] - a[l] <= c) ++r1; // r1 标记减后第一个 > c 的地方
		while (r2 <= n && a[r2] - a[l] < c) ++r2; // r2 标记减后第一个 >= c 的地方
		if (a[r2] - a[l] == c && a[r1 - 1] - a[l] == c) ans += r1 - r2;
	}
	cout << ans;
	return 0;
}
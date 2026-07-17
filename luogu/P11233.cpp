//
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
const int MAXN = 2e5 + 10, MAXA = 1e6 + 10;
int t, n, a[MAXN], lst[MAXA];
ll s[MAXN], dp[MAXN];
tplTp void Max(Tp &x, Tp y) { if (x < y) x = y; }
tplTp void Min(Tp &x, Tp y) { if (x > y) x = y; }
void Solve() {
	Mem(s, 0), Mem(dp, 0), Mem(lst, 0);
	rep(i, 2, n)
	s[i] = s[i - 1] + (a[i] == a[i - 1] ? a[i] : 0);
	rep(i, 1, n) {
		dp[i] = dp[i - 1];
		if (lst[a[i]])
			Max(dp[i], dp[lst[a[i]] + 1] + a[i] + s[i] - s[lst[a[i]] + 1]);
		lst[a[i]] = i;
	}
	cout << dp[n] << '\n';
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> t;
	while (t--) {
		cin >> n;
		rep(i, 1, n) cin >> a[i];
		Solve();
	}
	return 0;
}
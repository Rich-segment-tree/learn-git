//[CSP-S 2024] 超速检测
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
#define int ll
// #define double ldb
const int MAXN = 1e5 + 10, MAXM = MAXN;
ll t, n, m, L, V;
ll d[MAXN], v[MAXN], a[MAXN], p[MAXM];
ll ans1, ans2;
struct Chao {
	ll l, r;
} c[MAXN];
void Solve1() {
	rep(i, 1, n) {
		if (a[i] <= 0 && v[i] <= V) continue;
		if (a[i] >= 0 && v[i] > V) {
			int pos = std::lower_bound(p + 1, p + m + 1, d[i]) - p;
			if (pos <= m) c[++ans1] = {pos, m};
			continue;
		}
		if (a[i] > 0) {
			db x = (1.0 * V * V - 1.0 * v[i] * v[i]) / (2.0 * a[i]) + d[i];
			if (x >= L) continue;
			int pos = std::upper_bound(p + 1, p + m + 1, x) - p;
			if (pos <= m) c[++ans1] = {pos, m};
			continue;
		}
		if (a[i] < 0) {
			int pos1 = std::lower_bound(p + 1, p + m + 1, d[i]) - p;
			int pos2 = 0, l = pos1, r = m;
			while (l <= r) {
				int mid = (l + r) >> 1;
				db v = sqrt(1.0 * ::v[i] * ::v[i] + 2.0 * a[i] * (p[mid] - d[i]));
				if (v > V) {
					pos2 = mid;
					l = mid + 1;
				}
				else r = mid - 1;
			}
			if (pos1 <= pos2) c[++ans1] = {pos1, pos2};
			continue;
		}
	}
}
bool del[MAXN];
void Solve2() {
	Mem(del, 0);
	int mr = LLONG_MAX;
	pre(i, ans1, 1) {
		if (mr <= c[i].r) del[i] = 1;
		else mr = c[i].r;
	}
	int now = 0;
	rep(i, 1, ans1) {
		if (del[i]) continue;
		if (now < c[i].l) {
			ans2++;
			now = c[i].r;
		}
	}
	ans2 = m - ans2;
}
void Solve() {
	cin >> n >> m >> L >> V;
	rep(i, 1, n) cin >> d[i] >> v[i] >> a[i];
	rep(i, 1, m) cin >> p[i];
	ans1 = ans2 = 0;
	Solve1();
	std::sort(c + 1, c + ans1 + 1, [](Chao x, Chao y) {
		return x.l == y.l ? x.r > y.r : x.l < y.l;
	});
	Solve2();
	cout << ans1 << ' ' << ans2 << '\n';
}
signed main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> t;
	while (t--) Solve();
	return 0;
}
//数列分块入门 3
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
const int MAXN = 2e5 + 10;
ll a[MAXN], addtag[MAXN], sorted[MAXN];
int blo, bl[MAXN], l[MAXN], r[MAXN];
int n;
void SortBlo(int id) {
	rep(i, l[id], r[id]) sorted[i] = a[i];
	std::sort(sorted + l[id], sorted + r[id] + 1);
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n;
	blo = std::sqrt(n);
	rep(i, 1, n) {
		cin >> a[i];
		bl[i] = (i - 1) / blo + 1;
	}
	rep(i, 1, bl[n]) {
		l[i] = blo * (i - 1) + 1;
		r[i] = std::min(n, i * blo);
		SortBlo(i);
	}
	int q = n;
	while (q--) {
		int opt, x, y;
		ll c;
		cin >> opt >> x >> y >> c;
		if (opt == 0) {
			if (bl[x] == bl[y]) {
				rep(i, x, y) a[i] += c;
				SortBlo(bl[x]);
			}
			else {
				rep(i, x, r[bl[x]]) a[i] += c;
				SortBlo(bl[x]);
				rep(i, bl[x] + 1, bl[y] - 1) addtag[i] += c;
				rep(i, l[bl[y]], y) a[i] += c;
				SortBlo(bl[y]);
			}
		}
		else {
			ll ans = LLONG_MIN;
			if (bl[x] == bl[y]) {
				rep(i, x, y) {
					ll tmp = a[i] + addtag[bl[x]];
					if (ans < tmp && tmp < c) ans = tmp;
				}
			}
			else {
				rep(i, x, r[bl[x]]) {
					ll tmp = a[i] + addtag[bl[x]];
					if (ans < tmp && tmp < c) ans = tmp;
				}
				rep(i, l[bl[y]], y) {
					ll tmp = a[i] + addtag[bl[y]];
					if (ans < tmp && tmp < c) ans = tmp;
				}
				rep(i, bl[x] + 1, bl[y] - 1) {
					int pos = std::lower_bound(sorted + l[i], sorted + r[i] + 1, c - addtag[i]) - sorted;
					if (pos > l[i]) ans = std::max(ans, sorted[pos - 1] + addtag[i]);
				}
			}
			cout << (ans == LLONG_MIN ? -1 : ans) << '\n';
		}
	}
	return 0;
}
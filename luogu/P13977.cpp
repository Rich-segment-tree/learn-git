//数列分块入门 2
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
int n;
ll a[MAXN];
ll sorted[MAXN];
int blo, bl[MAXN];
ll addtag[MAXN];
int L(int x) {
	return blo * (x - 1) + 1;
}
int R(int x) {
	return std::min(n, x * blo);
}
void SortBlock(int id) {
	rep(i, L(id), R(id)) sorted[i] = a[i];
	std::sort(sorted + L(id), sorted + R(id) + 1);
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n;
	blo = std::sqrt(n * 1.0);
	rep(i, 1, n) {
		cin >> a[i];
		bl[i] = (i - 1) / blo + 1;
	}
	rep(i, 1, bl[n]) SortBlock(i);
	int q = n;
	while (q--) {
		int opt, l, r;
		ll c;
		cin >> opt >> l >> r >> c;
		if (opt == 0) {
			if (bl[l] == bl[r]) {
				rep(i, l, r) a[i] += c;
				SortBlock(bl[l]);
				continue;
			}
			rep(i, l, R(bl[l])) a[i] += c;
			SortBlock(bl[l]);
			rep(i, bl[l] + 1, bl[r] - 1) addtag[i] += c;
			rep(i, L(bl[r]), r) a[i] += c;
			SortBlock(bl[r]);
		}
		else {
			c = c * c;
			int ans = 0;
			if (bl[l] == bl[r]) {
				rep(i, l, r)
				if (a[i] + addtag[bl[l]] < c)
					++ans;
			}
			else {
				rep(i, l, R(bl[l]))
				if (a[i] + addtag[bl[l]] < c)
					++ans;
				rep(i, bl[l] + 1, bl[r] - 1)
				ans += (std::lower_bound(sorted + L(i), sorted + R(i) + 1, c - addtag[i]) - (sorted + L(i)));
				rep(i, L(bl[r]), r)
				if (a[i] + addtag[bl[r]] < c)
					++ans;
			}
			cout << ans << '\n';
		}
	}
	return 0;
}
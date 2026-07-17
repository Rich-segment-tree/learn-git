//数列分块入门 1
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
const int MAXN = 3e5 + 10;
int n;
ll a[MAXN], c;
ll addtag[MAXN];
int blo, bl[MAXN];
int getl(int x) {
	return blo * (x - 1) + 1;
}
int getr(int x) {
	return x * blo;
}
int getblo(int x) {
	return (x - 1) / blo + 1;
}
signed main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n;
	blo = std::sqrt(n);
	rep(i, 1, n) cin >> a[i];
	rep(i, 1, n) bl[i] = (i - 1) / blo + 1;
	int tmp = n;
	while (tmp--) {
		int opt, l, r;
		ll c;
		cin >> opt >> l >> r >> c;
		if (opt == 0) {
			if (bl[l] == bl[r]) {
				rep(i, l, r) a[i] += c;
				continue;
			}
			rep(i, l, getr(bl[l]))
			a[i] += c;
			rep(i, getl(bl[r]), r)
			a[i] += c;
			rep(i, bl[l] + 1, bl[r] - 1)
			addtag[i] += c;
		}
		else
			cout << a[r] + addtag[bl[r]] << '\n';
	}
	return 0;
}
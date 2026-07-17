//匹配统计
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
// #define int ll
// #define double ldb
const int MAXN = 2e5 + 10;
const ull base = 257;
int n, m, q;
char a[MAXN], b[MAXN];
ull ha[MAXN], hb[MAXN];
ull Qpow(ull a, ull b) {
	ull res = 1;
	for (; b; a = a * a, b >>= 1)
		if (b & 1) res = res * a;
	return res;
}
ull Geta(int l, int r) {
	return ha[r] - ha[l - 1] * Qpow(base, r - l + 1);
}
ull Getb(int l, int r) {
	return hb[r] - hb[l - 1] * Qpow(base, r - l + 1);
}
int ans[MAXN];
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m >> q;
	cin >> a + 1 >> b + 1;
	rep(i, 1, n) ha[i] = ha[i - 1] * base + a[i];
	rep(i, 1, m) hb[i] = hb[i - 1] * base + b[i];
	rep(i, 1, n) {
		int l = 0, r = std::min(m, n - i + 1), res = 0;
		while (l < r) {
			int mid = (l + r + 1) >> 1;
			if (Geta(i, i + mid - 1) == Getb(1, mid))
				l = mid;
			else r = mid - 1;
		}
		//if(a[i + l - 1] != b[l]) l = 0;
		++ans[l];
	}
	while (q--) {
		int x;
		cin >> x;
		cout << ans[x] << '\n';
	}
	return 0;
}
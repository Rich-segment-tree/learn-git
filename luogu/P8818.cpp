//[CSP-S 2022] ²ßÂÔÓÎÏ·
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(int i = (a); i >= (b); --i)
#define il inline
#define bin(i) (1 << (i))
#define mem(a, b) memset(a, b, sizeof a)
#define debug(x) cerr << #x << '=' << x << ' '
#define int ll
const int N = 1e5 + 10, INF = LLONG_MAX;
int n, m, q;
int a[N], aa[N], b[N], Log2[N];
il int max(int x, int y) {
	return x > y ? x : y;
}
il int min(int x, int y) {
	return x < y ? x : y;
}
template<typename T, const int N, T(*func)(T, T)>
class sparse_table {
  private:
	T st[N][22];
  public:
	il sparse_table() {
		clear();
	}
	il void clear() {
		mem(st, 0);
	}
	il void build_st(int *a, int n) {
		rep(i, 1, n) st[i][0] = a[i];
		rep(j, 1, Log2[n])
		for (int i = 1; i + bin(j) - 1 <= n; ++i)
			st[i][j] = (*func)(st[i][j - 1], st[i + bin(j - 1)][j - 1]);
	}
	il T query(const int l, const int r) {
		int k = Log2[r - l + 1];
		return (*func)(st[l][k], st[r - bin(k) + 1][k]);
	}
};
sparse_table<int, N, max> amax;
sparse_table<int, N, min> amin;
sparse_table<int, N, max> afmax;
sparse_table<int, N, min> azmin;
sparse_table<int, N, max> bmax;
sparse_table<int, N, min> bmin;
signed main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0), std::cout.tie(0);
	rep(i, 2, N - 1) Log2[i] = Log2[i >> 1] + 1;
	cin >> n >> m >> q;
	rep(i, 1, n) cin >> a[i];
	rep(i, 1, m) cin >> b[i];
	amax.build_st(a, n);
	amin.build_st(a, n);
	bmax.build_st(b, m);
	bmin.build_st(b, m);
	rep(i, 1, n) {
		if (a[i] >= 0) aa[i] = -INF;
		else aa[i] = a[i];
	}
	afmax.build_st(aa, n);
	rep(i, 1, n) {
		if (a[i] < 0) aa[i] = INF;
		else aa[i] = a[i];
	}
	azmin.build_st(aa, n);
	while (q--) {
		int l1, r1, l2, r2;
		cin >> l1 >> r1 >> l2 >> r2;
		int ans = -INF;
		int amaxx = ::amax.query(l1, r1);
		int aminn = ::amin.query(l1, r1);
		int afmaxx = ::afmax.query(l1, r1);
		int azminn = ::azmin.query(l1, r1);
		int bmaxx = ::bmax.query(l2, r2);
		int bminn = ::bmin.query(l2, r2);
		ans = max(ans, amaxx * (amaxx >= 0 ? bminn : bmaxx));
		ans = max(ans, aminn * (aminn >= 0 ? bminn : bmaxx));
		if (afmaxx != -INF) ans = max(ans, afmaxx * (afmaxx >= 0 ? bminn : bmaxx));
		if (azminn != INF) ans = max(ans, azminn * (azminn >= 0 ? bminn : bmaxx));
		cout << ans << '\n';
	}
	return 0;
}

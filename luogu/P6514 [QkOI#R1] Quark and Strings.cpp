// P6514 [QkOI#R1] Quark and Strings
#include <bits/stdc++.h>
using std::cin; using std::cout;
using ll = long long;
const int MAXN = 1e5 + 5;
int n, q;
struct stru {
	int id, l, _r;
} a[MAXN];
int ans[MAXN];
struct BIT {
	int t[MAXN];
	void Add(int p, int v) {
		for (int i = p; i <= n; i += (i & (-i)))
			t[i] += v;
	}
	int Query(int v) {
		int res = 0;
		for (int i = v; i; i -= (i & (-i)))
			res += t[i];
		return res;
	}
} T;
void CDQ(int L, int R) {
	if (L >= R) return;
	int mid = (L + R) >> 1;
	CDQ(L, mid), CDQ(mid + 1, R);
	auto cmp = [&](stru &a, stru &b) {
		return a._r != b._r ? a._r < b._r : a.l < b.l;
	};
	std::sort(a + L, a + mid + 1, cmp);
	std::sort(a + mid + 1, a + R + 1, cmp);
	int i = L;
	for (int j = mid + 1; j <= R; ++j) {
		while (i <= mid && a[i]._r <= a[j]._r) {
			if (a[i].id == 0) T.Add(a[i].l, 1);
			++i;
		}
		if(a[j].id) ans[a[j].id] += T.Query(a[j].l);
	}
	for (int j = L; j < i; ++j) if (a[j].id == 0) T.Add(a[j].l, -1);
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> q;
	int cnt = 0;
	for (int i = 1; i <= q; ++i) {
		int op, l, r; cin >> op >> l >> r;
		if (op == 1) a[i] = {0, l, -r};
		else a[i] = {++cnt, l, -r};
	}
	CDQ(1, q);
	for (int i = 1; i <= cnt; ++i) cout << ans[i] << '\n';
	return 0;
}

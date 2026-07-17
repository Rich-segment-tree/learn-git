//  [HEOI2012] 采花
#include <bits/stdc++.h>
using std::cin; using std::cout;
const int MAXN = 2e6 + 5;
int n, c, m;
int x[MAXN], lst1[MAXN], lst2[MAXN];
struct Que {
	int l, id;
};
std::vector<Que> ask[MAXN];
int ans[MAXN];
#define mid ((l + r) >> 1)
#define ls (p << 1)
#define rs (p << 1 | 1)
#define lson ls, l, mid
#define rson rs, mid + 1, r
struct Sgt {
	int t[MAXN << 2];
	void Modify(int p, int l, int r, int x, int v) {
		if (l == r) {
			t[p] += v;
			return;
		}
		if (x <= mid) Modify(lson, x, v);
		else Modify(rson, x, v);
		t[p] = t[ls] + t[rs];
	}
	int Query(int p, int l, int r, int x, int y) {
		if (x <= l && r <= y) return t[p];
		if (y <= mid) return Query(lson, x, y);
		if (x > mid) return Query(rson, x, y);
		return Query(lson, x, y) + Query(rson, x, y);
	}
} T;
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> c >> m;
	for (int i = 1; i <= n; ++i) {
		cin >> x[i];
	}
	for (int i = 1; i <= m; ++i) {
		int l, r; cin >> l >> r;
		ask[r].push_back({l, i});
	}
	for (int i = 1; i <= n; ++i) {
		if (lst2[x[i]]) {
			T.Modify(1, 1, n, lst2[x[i]], -1);
			T.Modify(1, 1, n, lst1[x[i]], 1);
			lst2[x[i]] = lst1[x[i]];
			lst1[x[i]] = i;
		}
		else if (lst1[x[i]]) {
			T.Modify(1, 1, n, lst1[x[i]], 1);
			lst2[x[i]] = lst1[x[i]];
			lst1[x[i]] = i;
		}
		else {
			lst1[x[i]] = i;
		}
		for (auto que : ask[i]) {
			ans[que.id] = T.Query(1, 1, n, que.l, i);
		}

	}
	for (int i = 1; i <= m; ++i) cout << ans[i] << '\n';
	return 0;
}

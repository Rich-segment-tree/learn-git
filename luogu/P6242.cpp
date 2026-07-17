// 【模板】线段树 3（区间最值操作、区间历史最值）
#include <bits/stdc++.h>
using std::cin; using std::cout; using std::max;
using ll = long long;

const int MAXN = 5e5 + 10;
const ll INF = 0x3f3f3f3f3f3f3f3fll;
int n, m, a[MAXN];
class SegmentTree {
#define ls (p << 1)
#define rs (p << 1 | 1)
#define mid ((l + r) >> 1)
#define lson ls, l, mid
#define rson rs, mid + 1, r
	struct Node {
		// info
		ll sum, mx, mx2, mxh; // 和、最大值、严格次大值，历史最大值
		ll nummx; // 最大值个数
		// tag
		ll mxadd, mxaddh; // 最大值加法 tag, 历史最大值加法 tag
		ll nmxadd, nmxaddh; // 非最大值加法 tag, 非历史最大值加法 tag
	} t[MAXN << 2];
	void PushUp(int p) {
		t[p].sum = t[ls].sum + t[rs].sum;
		t[p].mx = max(t[ls].mx, t[rs].mx);
		t[p].mxh = max(t[ls].mxh, t[rs].mxh);
		if (t[ls].mx == t[rs].mx) {
			t[p].nummx = t[ls].nummx + t[rs].nummx;
			t[p].mx2 = max(t[ls].mx2, t[rs].mx2);
		}
		else if (t[ls].mx > t[rs].mx) {
			t[p].nummx = t[ls].nummx;
			t[p].mx2 = max(t[ls].mx2, t[rs].mx);
		}
		else if (t[ls].mx < t[rs].mx) {
			t[p].nummx = t[rs].nummx;
			t[p].mx2 = max(t[rs].mx2, t[ls].mx);
		}
	}
	/* val 最大值加的数 valh 历史最大值加的数 nval 非最大值加的数 nvalh 历史非最大值加的数 */
	void ApplyAdd(int p, int l, int r, ll val, ll valh, ll nval, ll nvalh) {
		t[p].mxh = max(t[p].mxh, t[p].mx + valh);
		t[p].sum += t[p].nummx * val + (r - l + 1 - t[p].nummx) * nval;
		t[p].mx += val;
		if (t[p].mx2 != -INF) t[p].mx2 += nval;
		t[p].mxaddh = max(t[p].mxaddh, t[p].mxadd + valh);
		t[p].nmxaddh = max(t[p].nmxaddh, t[p].nmxadd + nvalh);
		t[p].mxadd += val;
		t[p].nmxadd += nval;
	}
	void PushDown(int p, int l, int r) {
		int maxn = max(t[ls].mx, t[rs].mx);
		if (t[ls].mx == maxn) ApplyAdd(lson, t[p].mxadd, t[p].mxaddh, t[p].nmxadd, t[p].nmxaddh);
		else ApplyAdd(lson, t[p].nmxadd, t[p].nmxaddh, t[p].nmxadd, t[p].nmxaddh);
		if (t[rs].mx == maxn) ApplyAdd(rson, t[p].mxadd, t[p].mxaddh, t[p].nmxadd, t[p].nmxaddh);
		else ApplyAdd(rson, t[p].nmxadd, t[p].nmxaddh, t[p].nmxadd, t[p].nmxaddh);
		t[p].mxadd = t[p].mxaddh = t[p].nmxadd = t[p].nmxaddh = 0;
	}
  public:
	void BuildTree(int p, int l, int r) {
		if (l == r) {
			t[p].sum = t[p].mx = t[p].mxh = a[l];
			t[p].nummx = 1;
			t[p].mx2 = -INF;
			t[p].mxadd = t[p].mxaddh = t[p].nmxadd = t[p].nmxaddh = 0;
			return;
		}
		BuildTree(lson), BuildTree(rson);
		PushUp(p);
	}
	void ModifyAdd(int p, int l, int r, int x, int y, ll k) {
		if (x <= l && r <= y) {
			ApplyAdd(p, l, r, k, k, k, k);
			return;
		}
		PushDown(p, l, r);
		if (x <= mid) ModifyAdd(lson, x, y, k);
		if (y > mid) ModifyAdd(rson, x, y, k);
		PushUp(p);
	}
	void ModifyMin(int p, int l, int r, int x, int y, ll v) {
		if (t[p].mx <= v) return;
		if (x <= l && r <= y && t[p].mx2 <= v) {
			ApplyAdd(p, l, r, v - t[p].mx, v - t[p].mx, 0, 0);
			return;
		}
		PushDown(p, l, r);
		if (x <= mid) ModifyMin(lson, x, y, v);
		if (y > mid) ModifyMin(rson, x, y, v);
		PushUp(p);
	}
	ll QuerySum(int p, int l, int r, int x, int y) {
		if (x <= l && r <= y) return t[p].sum;
		PushDown(p, l, r);
		if (y <= mid) return QuerySum(lson, x, y);
		if (x > mid) return QuerySum(rson, x, y);
		return QuerySum(lson, x, y) + QuerySum(rson, x, y);
	}
	ll QueryMax(int p, int l, int r, int x, int y) {
		if (x <= l && r <= y) return t[p].mx;
		PushDown(p, l, r);
		if (y <= mid) return QueryMax(lson, x, y);
		if (x > mid) return QueryMax(rson, x, y);
		return max(QueryMax(lson, x, y), QueryMax(rson, x, y));
	}
	ll QueryMaxh(int p, int l, int r, int x, int y) {
		if (x <= l && r <= y) return t[p].mxh;
		PushDown(p, l, r);
		if (y <= mid) return QueryMaxh(lson, x, y);
		if (x > mid) return QueryMaxh(rson, x, y);
		return max(QueryMaxh(lson, x, y), QueryMaxh(rson, x, y));
	}
} T;
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m;
	for (int i = 1; i <= n; ++i) cin >> a[i];
	T.BuildTree(1, 1, n);
	while (m--) {
		int op, l, r, x; cin >> op >> l >> r;
		if (op == 1) {
			cin >> x;
			T.ModifyAdd(1, 1, n, l, r, x);
		}
		if (op == 2) {
			cin >> x;
			T.ModifyMin(1, 1, n, l, r, x);
		}
		if (op == 3) cout << T.QuerySum(1, 1, n, l, r) << '\n';
		if (op == 4) cout << T.QueryMax(1, 1, n, l, r) << '\n';
		if (op == 5) cout << T.QueryMaxh(1, 1, n, l, r) << '\n';
	}
	return 0;
}

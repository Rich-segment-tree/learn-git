// [传智杯 #3 决赛] 序列
#include <bits/stdc++.h>
using ll = long long;
using std::cin; using std::cout;
const int MAXN = 1e5 + 5;
const ll INF = 0x3f3f3f3f3f3f3f3fll;
int n, m;
int a[MAXN];
#define mid ((l + r) >> 1)
#define ls (p << 1)
#define rs (p << 1 | 1)
#define lson ls, l, mid
#define rson rs, mid + 1, r
struct Node {
	ll mxn, lmx, rmx, sum;
	ll flag;
	Node() : mxn(-INF), lmx(-INF), rmx(-INF), sum(0), flag(-1) {}
} t[MAXN << 2];
Node Merge (const Node &l, const Node &r) {
	Node res;
	res.sum = l.sum + r.sum;
	res.lmx = std::max(l.lmx, l.sum + r.lmx);
	res.rmx = std::max(l.rmx + r.sum, r.rmx);
	res.mxn = std::max({l.mxn, r.mxn, l.rmx + r.lmx});
	res.flag = l.flag & r.flag;
	return res;
}
void BuildTree(int p, int l, int r) {
	if (l == r) {
		t[p].lmx = t[p].rmx = t[p].mxn = t[p].sum = a[l];
		t[p].flag = a[l];
		return;
	}
	BuildTree(lson); BuildTree(rson);
	t[p] = Merge(t[ls], t[rs]);
}
void Modify(int p, int l, int r, int x, int y, int k) {
	if ((t[p].flag & k) == k) return; // 都有就不需要或了
	if (l == r) {
		ll tmp = t[p].sum | k;
		t[p].lmx = t[p].rmx = t[p].mxn = t[p].sum = tmp;
		t[p].flag = tmp;
		return;
	}
	if (x <= mid) Modify(lson, x, y, k);
	if (y > mid) Modify(rson, x, y, k);
	t[p] = Merge(t[ls], t[rs]);
}
Node Query(int p, int l, int r, int x, int y) {
	if (x <= l && r <= y) return t[p];
	if (y <= mid) return Query(lson, x, y);
	if (x > mid) return Query(rson, x, y);
	return Merge(Query(lson, x, y), Query(rson, x, y));
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m;
	for (int i = 1; i <= n; ++i) cin >> a[i];
	BuildTree(1, 1, n);
	while (m--) {
		int op, l, r, k;
		cin >> op >> l >> r;
		if (op == 1) {
			cout << std::max(0ll, Query(1, 1, n, l, r).mxn) << '\n';
		}
		else {
			cin >> k;
			Modify(1, 1, n, l, r, k);
		}
	}
	return 0;
}

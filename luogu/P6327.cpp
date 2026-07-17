// 区间加区间 sin 和
#include <bits/stdc++.h>
using std::cin; using std::cout;
using std::fixed; using std::setprecision;
using db = double;
using ll = long long;
const int MAXN = 2e5 + 5;
int n, m;
int a[MAXN];
struct Node {
	db sins, coss;
	ll add;
} t[MAXN << 2];
#define ls (p << 1)
#define rs (p << 1 | 1)
#define mid ((l + r) >> 1)
#define lson ls, l, mid
#define rson rs, mid + 1, r
void PushUp(int p) {
	t[p].sins = t[ls].sins + t[rs].sins;
	t[p].coss = t[ls].coss + t[rs].coss;
}
void ApplyAdd(int p, ll x, db sinx, db cosx) {
	db sina = t[p].sins, cosa = t[p].coss;
	t[p].sins = sina * cosx + cosa * sinx;
	t[p].coss = cosa * cosx - sina * sinx;
	t[p].add += x;
}
void PushDown(int p) {
	if (t[p].add) {
		db sinx = sin(t[p].add), cosx = cos(t[p].add);
		ApplyAdd(ls, t[p].add, sinx, cosx);
		ApplyAdd(rs, t[p].add, sinx, cosx);
		t[p].add = 0;
	}
}
void BuildTree(int p, int l, int r) {
	if (l == r) {
		t[p].sins = sin(a[l]);
		t[p].coss = cos(a[l]);
		t[p].add = 0;
		return;
	}
	BuildTree(lson), BuildTree(rson);
	PushUp(p);
}
void Modify(int p, int l, int r, int x, int y, ll v, db sinv, db cosv) {
	if (x <= l && r <= y) {
		ApplyAdd(p, v, sinv, cosv);
		return;
	}
	PushDown(p);
	if (x <= mid) Modify(lson, x, y, v, sinv, cosv);
	if (y > mid) Modify(rson, x, y, v, sinv, cosv);
	PushUp(p);
}
db Query(int p, int l, int r, int x, int y) {
	if (x <= l && r <= y) return t[p].sins;
	PushDown(p);
	if (y <= mid) return Query(lson, x, y);
	if (x > mid) return Query(rson, x, y);
	return Query(lson, x, y) + Query(rson, x, y);
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n;
	for (int i = 1; i <= n; ++i) cin >> a[i];
	BuildTree(1, 1, n);
	cin >> m;
	while (m--) {
		int op, l, r, v;
		cin >> op >> l >> r;
		if (op == 1) {
			cin >> v;
			Modify(1, 1, n, l, r, v, sin(v), cos(v));
		}
		else
			cout << fixed << setprecision(1) << Query(1, 1, n, l, r) << '\n';
	}
	return 0;
}

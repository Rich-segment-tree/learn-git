// gcd 区间
#include <bits/stdc++.h>
using std::cin; using std::cout;
const int MAXN = 1e3 + 5;
int Gcd(int a, int b) {
	for (; b; a %= b, std::swap(a, b)) {}
	return a;
}
int n, m;
int t[MAXN << 2];
int a[MAXN];
#define mid ((l + r) >> 1)
#define ls (p << 1)
#define rs (p << 1 | 1)
#define lson ls, l, mid
#define rson rs, mid + 1, r
void BuildTree(int p, int l, int r) {
	if (l == r) {
		t[p] = a[l];
		return;
	}
	BuildTree(lson); BuildTree(rson);
	t[p] = Gcd(t[ls], t[rs]);
}
int Query(int p, int l, int r, int x, int y) {
	if (x <= l && r <= y) return t[p];
	if (y <= mid) return Query(lson, x, y);
	if (x > mid) return Query(rson, x, y);
	return Gcd(Query(lson, x, y), Query(rson, x, y));
}
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m;
	for (int i = 1; i <= n; ++i) cin >> a[i];
	BuildTree(1, 1, n);
	while (m--) {
		int l, r; cin >> l >> r;
		cout << Query(1, 1, n, l, r) << '\n';
	}
	return 0;
}

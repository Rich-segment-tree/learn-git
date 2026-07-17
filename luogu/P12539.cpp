// [XJTUPC 2025] 结束乐队
#include <bits/stdc++.h>
using std::cin; using std::cout;
const int MAXN = 5e5 + 5;
int n, a[MAXN], k;
int pos[MAXN];
struct Sgt {
#define mid ((l + r) >> 1)
#define ls (p << 1)
#define rs (p << 1 | 1)
#define lson ls, l, mid
#define rson rs, mid + 1, r
	struct Node {
		int mn;
	} t[MAXN << 2];
	Node Merge(const Node &l, const Node &r) {
		Node res;
		res.mn = std::min(l.mn, r.mn);
		return res;
	}
	void BuildTree(int p, int l, int r) {
		if (l == r) {
			t[p].mn = a[l];
			return;
		}
		BuildTree(lson); BuildTree(rson);
		t[p] = Merge(t[ls], t[rs]);
	}
	void Modify(int p, int l, int r, int x, int w) {
		if (l == r) {
			t[p].mn = w;
			return;
		}
		if (x <= mid) Modify(lson, x, w);
		else Modify(rson, x, w);
		t[p] = Merge(t[ls], t[rs]);
	}
	Node Query(int p, int l, int r, int x, int y) {
		if (x > y) return {0x3f3f3f3f};
		if (x <= l && r <= y) return t[p];
		if (y <= mid) return Query(lson, x, y);
		if (x > mid) return Query(rson, x, y);
		return Merge(Query(lson, x, y), Query(rson, x, y));
	}
} T;
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n;
	for (int i = 1; i <= n; ++i) {
		cin >> a[i];
		pos[a[i]] = i;
	}
	T.BuildTree(1, 1, n);
	cin >> k;
	while (k--) {
		int l, r;
		cin >> l >> r;
		int ans = std::min(T.Query(1, 1, n, 1, l - 1).mn, T.Query(1, 1, n, r + 1, n).mn);
		if (ans >= n) cout << "peace\n";
		else {
			cout << ans << '\n';
			T.Modify(1, 1, n, pos[ans], ans + 1);
			T.Modify(1, 1, n, pos[ans + 1], ans);
			std::swap(pos[ans], pos[ans + 1]);
		}
	}
	return 0;
}

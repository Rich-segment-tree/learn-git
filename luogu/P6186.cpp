// [NOI Online #1 提高组] 冒泡排序
#include <bits/stdc++.h>
using ll = long long;
using std::cin; using std::cout;
const int MAXN = 2e5 + 10;
int n, m, a[MAXN];
int b[MAXN];
struct Sgt {
#define mid ((l + r) >> 1)
#define ls (p << 1)
#define rs (p << 1 | 1)
#define lson ls, l, mid
#define rson rs, mid + 1, r
	struct Node {
		ll sum;
		ll cnt;
	} t[MAXN << 2];
	Node Merge(const Node &l, const Node &r) {
		Node res;
		res.sum = l.sum + r.sum;
		res.cnt = l.cnt + r.cnt;
		return res;
	}
	void PushUp(int p) { t[p] = Merge(t[ls], t[rs]); }
	void BuildTree(int p, int l, int r) {
		if (l == r) {
			t[p].sum = 0;
			t[p].cnt = 0;
			return;
		}
		BuildTree(lson);
		BuildTree(rson);
		PushUp(p);
	}
	void Modify(int p, int l, int r, int x, int w) {
		if (l == r) {
			t[p].cnt += w;
			t[p].sum = (ll)x * t[p].cnt;
			return;
		}
		if (x <= mid) Modify(lson, x, w);
		else Modify(rson, x, w);
		PushUp(p);
	}
	Node Query(int p, int l, int r, int x, int y) {
		if (x > y) return {0, 0};
		if (x <= l && r <= y) return t[p];
		if (y <= mid) return Query(lson, x, y);
		if (x > mid) return Query(rson, x, y);
		return Merge(Query(lson, x, y), Query(rson, x, y));
	}
} T;
struct BinaryIndexTree {
	int t[MAXN];
	int LowBit(int x) { return x & (-x); }
	void Add(int p, int v) {
		if (p <= 0) return;
		for (; p <= n; p += LowBit(p))
			t[p] += v;
	}
	int Sum(int p) {
		if (p < 0) return 0;
		int res = 0;
		for (; p; p -= LowBit(p)) res += t[p];
		return res;
	}
	int Query(int l, int r) {
		if (l > r) return 0;
		return Sum(r) - Sum(l - 1);
	}
} BIT;
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m;
	for (int i = 1; i <= n; ++i) {
		cin >> a[i];
		b[i] = BIT.Query(a[i] + 1, n);
		BIT.Add(a[i], 1);
		T.Modify(1, 0, n, b[i], 1);
	}
	while (m--) {
		int t, c; cin >> t >> c;
		if (t == 1) {
			int x = c;
			x = std::min(x, n - 1);
			if (a[x] < a[x + 1]) {
				T.Modify(1, 0, n, b[x], -1);
				T.Modify(1, 0, n, b[x] + 1, 1);
				b[x]++;
				std::swap(a[x], a[x + 1]);
				std::swap(b[x], b[x + 1]);
			}
			else if (a[x] > a[x + 1]) {
				T.Modify(1, 0, n, b[x + 1], -1);
				T.Modify(1, 0, n, b[x + 1] - 1, 1);
				b[x + 1]--;
				std::swap(a[x], a[x + 1]);
				std::swap(b[x], b[x + 1]);
			}

		}
		else {
			int k = c;
			auto res = T.Query(1, 0, n, k + 1, n);
			ll ans = res.sum - k * res.cnt;
			cout << ans << '\n';
		}
	}
	return 0;
}

// [NOI2016] 区间
#include <bits/stdc++.h>
using std::cin; using std::cout;
const int MAXN = 5e5 + 5;
int n, m;
struct Segment {
	int l, r, len;
	bool operator < (const Segment &oth) const {
		return len < oth.len;
	}
} seg[MAXN];
std::vector<int> p;
int ans = 0x3f3f3f3f;
#define mid ((l + r) >> 1)
#define ls (p << 1)
#define rs (p << 1 | 1)
#define lson ls, l, mid
#define rson rs, mid + 1, r
struct Sgt {
	struct Node {
		int mx;
		int add;
		Node() : mx(0), add(0) {}
	} t[MAXN << 3];
	Node Merge(const Node &l, const Node &r) {
		Node res;
		res.mx = std::max(l.mx, r.mx);
		res.add = 0;
		return res;
	}
	void ApplyAdd(int p, int v) {
		t[p].mx += v;
		t[p].add += v;
	}
	void PushDown(int p) {
		if (t[p].add) {
			ApplyAdd(ls, t[p].add);
			ApplyAdd(rs, t[p].add);
			t[p].add = 0;
		}
	}
	void Modify(int p, int l, int r, int x, int y, int v) {
		if (x <= l && r <= y) {
			ApplyAdd(p, v);
			return;
		}
		PushDown(p);
		if (x <= mid) Modify(lson, x, y, v);
		if (y > mid) Modify(rson, x, y, v);
		t[p] = Merge(t[ls], t[rs]);
	}
} T;
int main() {
	cin.tie(nullptr)->sync_with_stdio(false);
	cin >> n >> m;
	for (int i = 1; i <= n; ++i) {
		cin >> seg[i].l >> seg[i].r;
		seg[i].len = seg[i].r - seg[i].l;
		p.emplace_back(seg[i].l);
		p.emplace_back(seg[i].r);
	}
	std::sort(p.begin(), p.end());
	std::sort(seg + 1, seg + n + 1);
	p.erase(std::unique(p.begin(), p.end()), p.end());
	for (int i = 1; i <= n; ++i) {
		seg[i].l = std::lower_bound(p.begin(), p.end(), seg[i].l) - p.begin() + 1;
		seg[i].r = std::lower_bound(p.begin(), p.end(), seg[i].r) - p.begin() + 1;
	}
	int len = p.size();
//	for (int i = 1; i <= n; ++i) {
//		cout << seg[i].l << ' ' << seg[i].r << ' ' << seg[i].len << '\n';
//	}
	for (int i = 1, j = 1; i <= n; ++i) {
		T.Modify(1, 1, len, seg[i].l, seg[i].r, 1);
		while (T.t[1].mx >= m && j <= i) {
			ans = std::min(ans, seg[i].len - seg[j].len);
			T.Modify(1, 1, len, seg[j].l, seg[j].r, -1);
			++j;
		}
	}
	cout << (ans == 0x3f3f3f3f ? -1 : ans);
	return 0;
}

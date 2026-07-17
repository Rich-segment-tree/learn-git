//��ģ�塿ɨ���� & ���������
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define rep(i, a, b) for(int i = (a); i <= (b); ++i)
#define pre(i, a, b) for(int i = (a); i >= (b); --i)
// #define int ll
const int N = 1e5 + 10;
struct Line {
	int x, y1, y2, k;
	bool operator < (const Line &b) const {
		return x < b.x;
	}
} l[N << 1];
int y[N << 1];
int cntl, cnty;
class SegmentTree {
  private:
#define mid ((l + r) >> 1)
#define ls (p << 1)
#define rs (p << 1 | 1)
#define lson ls, l, mid
#define rson rs, mid + 1, r
	struct Node {
		ll len;
		int mark;
		Node(): len(0), mark(0) {}
	} t[N << 3];
	void PushUp(int p, int l, int r) {
		if (t[p].mark) t[p].len = y[r + 1] - y[l];
		else t[p].len = t[ls].len + t[rs].len;
	}
  public:
	void Modify(int p, int l, int r, int x, int y, int v) {
		if (x <= l && r <= y) {
			t[p].mark += v;
			PushUp(p, l, r);
			return;
		}
		if (x <= mid) Modify(lson, x, y, v);
		if (y > mid) Modify(rson, x, y, v);
		PushUp(p, l, r);
	}
	ll Query() { return t[1].len; }
} T;
int Rank(int x) {
	return std::lower_bound(y + 1, y + cnty + 1, x) - y;
}
int n;
ll ans;
signed main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(0), std::cout.tie(0);
	cin >> n;
	rep(i, 1, n) {
		int x1, y1, x2, y2;
		cin >> x1 >> y1 >> x2 >> y2;
		l[++cntl] = {x1, y1, y2, 1};
		l[++cntl] = {x2, y1, y2, -1};
		y[++cnty] = y1;
		y[++cnty] = y2;
	}
	sort(l + 1, l + cntl + 1);
	sort(y + 1, y + cnty + 1);
	cnty = unique(y + 1, y + cnty + 1) - y - 1;
	rep(i, 1, cntl - 1) {
		T.Modify(1, 1, cnty, Rank(l[i].y1), Rank(l[i].y2) - 1, l[i].k);
		ans += 1ll * (l[i + 1].x - l[i].x) * T.Query();
	}
	cout << ans;
	return 0;
}
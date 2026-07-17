#include "headers/basic.h"
template<typename Tp, const int N>
class SegmentTree {
  public:
#define mid ((l + r) >> 1)
#define ls (p << 1)
#define rs (p << 1 | 1)
#define lson ls, l, mid
#define rson rs, mid + 1, r
	struct Node {
		Tp sum, maxn, minn, addtag, multag, covtag;
		Node(): sum(0), maxn(-INF), minn(INF), addtag(0), multag(1), covtag(-INF) {}
		Node operator + (Node &b) {
			Node res;
			res.sum = sum + b.sum;
			res.maxn = max(maxn, b.maxn);
			res.minn = min(minn, b.minn);
			return res;
		}
	} t[N << 2];
	void BuildTree(int p, int l, int r, Tp *a) {
		if (l == r) {
			t[p].sum = t[p].maxn = t[p].minn = a[l];
			return;
		}
		BuildTree(lson, a); BuildTree(rson, a);
		t[p] = t[ls] + t[rs];
	}
	void Modify(int p, int l, int r, int x, int y, Tp v, int flag) { // 区间加, 乘, 覆盖(1, 2, 3)
		if (r < x || y < l) return;
		if (x <= l && r <= y) {
			if (flag == 1) Add(p, l, r, v);
			if (flag == 2) Mul(p, v);
			if (flag == 3) Cov(p, l, r, v);
			return;
		}
		PushDown(p, l, r);
		if (x <= mid) Modify(lson, x, y, v, flag);
		if (y > mid) Modify(rson, x, y, v, flag);
		t[p] = t[ls] + t[rs];
	}
	Node Query(int p, int l, int r, int x, int y) {
		if (x <= l && r <= y) return t[p];
		PushDown(p, l, r);
		if (y <= mid) return Query(lson, x, y);
		if (x > mid) return Query(rson, x, y);
		return Query(lson, x, y) + Query(rson, x, y);
	}
  private:
	void Add(int p, int l, int r, Tp v) {
		t[p].sum += (r - l + 1) * v;
		t[p].addtag += v;
		t[p].maxn += v;
		t[p].minn += v;
	}
	void Mul(int p, Tp v) {
		t[p].multag *= v;
		t[p].addtag *= v;
		t[p].sum *= v;
		t[p].maxn *= v;
		t[p].minn *= v;
	}
	void Cov(int p, int l, int r, Tp v) {
		t[p].covtag = v;
		t[p].sum = (r - l + 1) * v;
		t[p].maxn = v;
		t[p].minn = v;
		t[p].addtag = 0;
		t[p].multag = 1;
	}
	void PushDown(int p, int l, int r) {
		if (t[p].covtag != -INF) {
			Cov(lson, t[p].covtag);
			Cov(rson, t[p].covtag);
			t[p].covtag = -INF;
		}
		if (t[p].multag != 1) {
			Mul(ls, t[p].multag);
			Mul(rs, t[p].multag);
			t[p].multag = 1;
		}
		if (t[p].addtag != 0) {
			Add(lson, t[p].addtag);
			Add(rson, t[p].addtag);
			t[p].addtag = 0;
		}
	}
#undef mid
#undef ls
#undef rs
#undef lson
#undef rson
};

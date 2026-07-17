#include "headers/basic.h"
template<typename Tp, const int N>
class DynamicSegmentTree {
  private:
#define mid ((l + r) >> 1)
#define ls t[p].lsonn
#define rs t[p].rsonn
#define lson ls, l, mid
#define rson rs, mid + 1, r
	int root, cnt;
	struct Node {
		int lsonn, rsonn;
		Tp sum, maxval, minval, addtag, multag, covtag;
		Node(): sum(0), maxval(-INF), minval(INF), addtag(0), multag(1), covtag(-INF), lsonn(0), rsonn(0) {}
		Node operator + (const Node &b) const {
			Node res;
			res.sum = sum + b.sum;
			res.maxval = max(maxval, b.maxval);
			res.minval = min(minval, b.minval);
			return res;
		}
	} t[N << 2];
  public:
	DynamicSegmentTree() { cnt = root = 1; }
	void Modify(int p, int l, int r, int x, int y, Tp v, int flag) {
		if (r < x || y < l) return;
		if (x <= l && r <= y) {
			if (flag == 1) Add(p, l, r, v);
			if (flag == 2) Mul(p, v);
			if (flag == 3) Cov(p, l, r, v);
			return;
		}
		PushDown(p, l, r);
		if (x <= mid) Modify(lson, x, y, v, flag);
		if (y > mid)	Modify(rson, x, y, v, flag);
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
	int NewNode() { return ++cnt; }
	void Add(int p, int l, int r, Tp v) {
		t[p].sum += (r - l + 1) * v;
		t[p].addtag += v;
		t[p].maxval += v;
		t[p].minval += v;
	}
	void Mul(int p, Tp v) {
		t[p].multag *= v;
		t[p].addtag *= v;
		t[p].sum *= v;
		t[p].maxval *= v;
		t[p].minval *= v;
	}
	void Cov(int p, int l, int r, Tp v) {
		t[p].covtag = v;
		t[p].sum = (r - l + 1) * v;
		t[p].maxval = v;
		t[p].minval = v;
		t[p].addtag = 0;
		t[p].multag = 1;
	}
	void PushDown(int p, int l, int r) {
		if (ls == 0) ls = NewNode();
		if (rs == 0) rs = NewNode();
		if (t[p].covtag != -INF) {
			Cov(ls, l, mid, t[p].covtag);
			Cov(rs, mid + 1, r, t[p].covtag);
			t[p].covtag = -INF;
		}
		if (t[p].multag != 1) {
			Mul(ls, t[p].multag);
			Mul(rs, t[p].multag);
			t[p].multag = 1;
		}
		if (t[p].addtag != 0) {
			Add(ls, l, mid, t[p].addtag);
			Add(rs, mid + 1, r, t[p].addtag);
			t[p].addtag = 0;
		}
	}
#undef mid
#undef ls
#undef rs
#undef lson
#undef rson
};

#include "headers/basic.h"
template<typename Tp, const int N>
class segment_tree {
  public:
#define mid ((l + r) >> 1)
#define ls (p << 1)
#define rs (p << 1 | 1)
#define lson ls, l, mid
#define rson rs, mid + 1, r
	struct Node {
		Tp sum, max, min, max2, min2; // 严格次大次小值
		int maxcnt, mincnt; // 最大最小值的出现次数
		Tp addtag, maxtag, mintag;
		Node operator + (const Node &b) const {
			Node res;
			res.addtag = 0;
			res.maxtag = -INF;
			res.mintag = INF;
			res.sum = sum + b.sum;
			res.max = max(max, b.max);
			res.min = min(min, b.min);
			if (max == b.max) {
				res.maxcnt = maxcnt + b.maxcnt;
				res.max2 = max(max2, b.max2);
			}
			if (max > b.max) {
				res.maxcnt = maxcnt;
				res.max2 = max(max2, b.max);
			}
			if (max < b.max) {
				res.maxcnt = b.maxcnt;
				res.max2 = max(max, b.max2);
			}
			if (min == b.min) {
				res.mincnt = mincnt + b.mincnt;
				res.min2 = min(min2, b.min2);
			}
			if (min > b.min) {
				res.mincnt = b.mincnt;
				res.min2 = min(min, b.min2);
			}
			if (min < b.min) {
				res.mincnt = mincnt;
				res.min2 = min(min2, b.min);
			}
			return res;
		}
	} t[N << 2];
	void BuildTree(int p, int l, int r, Tp *a) {
		t[p].mintag = INF;
		t[p].maxtag = -INF;
		if (l == r) {
			t[p].sum = t[p].max = t[p].min = a[l];
			t[p].min2 = INF;
			t[p].max2 = -INF;
			t[p].maxcnt = t[p].mincnt = 1;
			return;
		}
		BuildTree(lson, a);
		BuildTree(rson, a);
		t[p] = t[ls] + t[rs];
	}
	void ModifyAdd(int p, int l, int r, int x, int y, Tp v) {
		if (x <= l && r <= y) {
			Apply_add(p, l, r, v);
			return;
		}
		PushDown(p, l, r);
		if (x <= mid) ModifyAdd(lson, x, y, v);
		if (y > mid) ModifyAdd(rson, x, y, v);
		t[p] = t[ls] + t[rs];
	}
	void ModifyMax(int p, int l, int r, int x, int y, Tp v) { // 区间小于 v 的数赋值成 v
		if (t[p].min >= v) return;
		if (x <= l && r <= y && t[p].min2 > v) {
			Apply_max(p, v); // 对于次小值比 v 大的，把最小值修改了
			return;
		}
		PushDown(p, l, r);
		if (x <= mid) ModifyMax(lson, x, y, v);
		if (y > mid) ModifyMax(rson, x, y, v);
		t[p] = t[ls] + t[rs];
	}
	void ModifyMin(int p, int l, int r, int x, int y, Tp v) { // 区间大于 v 的数赋值成 v
		if (t[p].max <= v) return;
		if (x <= l && r <= y && t[p].max2 < v) {
			Apply_min(p, v); // 对于次大值比 v 小的，把最大值修改了
			return;
		}
		PushDown(p, l, r);
		if (x <= mid) ModifyMin(lson, x, y, v);
		if (y > mid) ModifyMin(rson, x, y, v);
		t[p] = t[ls] + t[rs];
	}
	Node Query(int p, int l, int r, int x, int y) {
		if (x <= l && r <= y) return t[p];
		PushDown(p, l, r);
		if (y <= mid) return Query(lson, x, y);
		if (x > mid) return Query(rson, r, x, y);
		return Query(lson, x, y) + Query(rson, r, x, y);
	}
  private:
	void Apply_add(int p, int l, int r, Tp v) {
		t[p].sum += (r - l + 1) * v;
		t[p].addtag += v;
		t[p].max += v;
		t[p].min += v;
		if (t[p].min2 != INF) t[p].min2 += v;
		if (t[p].max2 != -INF) t[p].max2 += v;
		if (t[p].mintag != INF) t[p].mintag += v;
		if (t[p].maxtag != -INF) t[p].maxtag += v;
	}
	void Apply_max(int p, Tp v) {
		if (t[p].min > v) return; // 如果整个区间都比 v 大，就不去修改了
		t[p].sum += (v - t[p].min) * t[p].mincnt;
		if (t[p].max == t[p].min) t[p].max = v;
		if (t[p].max2 == t[p].min) t[p].max2 = v;
		if (t[p].mintag < v) t[p].mintag = v;
		t[p].min = v;
		t[p].maxtag = v;
	}
	void Apply_min(int p, Tp v) {
		if (t[p].max <= v) return; // 如果整个区间都比 v 小，就不去修改了
		t[p].sum += (v - t[p].max) * t[p].maxcnt;
		if (t[p].min == t[p].max) t[p].min = v;
		if (t[p].min2 == t[p].max) t[p].min2 = v;
		if (t[p].maxtag > v) t[p].maxtag = v;
		t[p].max = v;
		t[p].mintag = v;
	}
	void PushDown(int p, int l, int r) {
		if (t[p].addtag) {
			Apply_add(lson, t[p].addtag);
			Apply_add(rson, t[p].addtag);
			t[p].addtag = 0;
		}
		if (t[p].maxtag != -INF) {
			Apply_max(ls, t[p].maxtag);
			Apply_max(rs, t[p].maxtag);
			t[p].maxtag = -INF;
		}
		if (t[p].mintag != INF) {
			Apply_min(ls, t[p].mintag);
			Apply_min(rs, t[p].mintag);
			t[p].mintag = INF;
		}
	}
#undef mid
#undef ls
#undef rs
#undef lson
#undef rson
};

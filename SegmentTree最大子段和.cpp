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
		Tp sum, lmax, rmax, maxn; // 最大子段和
		Node(): sum(0), lmax(0), rmax(0), maxn(0) {}
		Node operator + (const Node &b) const {
			Node res;
			res.sum = sum + b.sum;
			res.lmax = max(lmax, sum + b.lmax);
			res.rmax = max(rmax + b.sum, b.rmax);
			res.maxn = max(maxn, b.maxn, rmax + b.lmax);
			return res;
		}
	} t[N << 2];
	void BuildTree(int p, int l, int r, Tp *a) {
		if (l == r) {
			t[p].lmax = t[p].rmax = t[p].maxn = a[l];
			return;
		}
		BuildTree(lson, a);
		BuildTree(rson, a);
		t[p] = t[ls] + t[rs];
	}
#undef mid
#undef ls
#undef rs
#undef lson
#undef rson
};

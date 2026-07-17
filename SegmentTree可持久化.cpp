#include "headers/basic.h"
template<typename Tp, int N>
class PersistentSegmentTree { // 可持久化线段树
  private:
#define mid ((l + r) >> 1)
#define ls t[p].lsonn
#define rs t[p].rsonn
#define lson ls, l, mid
#define rson rs, mid + 1, r
	int root[N], cnt;
	int NewNode() { return ++cnt; }
	int Clone(int p) {
		t[NewNode()] = t[p]; // 复制一个新节点
		return cnt; // 返回节点编号
	}
  public:
	struct Node {
		int lsonn, rsonn;
		Tp data;
	} t[N << 5];
	int BuildTree(int l, int r, Tp *a) {
		int p = NewNode(); // 动态开点
		if (l == r) {
			t[p].data = a[l];
			return p;
		}
		ls = BuildTree(l, mid, a);
		rs = BuildTree(mid + 1, r, a);
		return p; // 返回根节点
	}
	int Modify(int p, int l, int r, int x, Tp v) {
		p = Clone(p);
		if (l == r) {
			t[p].data = v;
			return p;
		}
		if (x <= mid) ls = Modify(lson, x, v);
		else rs = Modify(rson, x, v);
		return p;
	}
	Tp Query(int p, int l, int r, int x) {
		if (l == r) return t[p].data;
		if (x <= mid) return Query(lson, x);
		else return Query(rson, x);
	}
#undef mid
#undef ls
#undef rs
#undef lson
#undef rson
};

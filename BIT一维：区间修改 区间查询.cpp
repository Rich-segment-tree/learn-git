#include "headers/basic.h"
template<typename Tp, const int N>
class BinaryIndexTree {
  private:
	Tp t1[N], t2[N];
	int n;
	void Add(int p, Tp v) {
		for (int i = p; i <= n; i += LowBit(i))
			t1[i] += 1ll * v, t2[i] += 1ll * v * p;
	}
	Tp Sum(int p) {
		Tp res = 0;
		for (int i = p; i; i -= LowBit(i))
			res += 1ll * (p + 1) * t1[i] - t2[i];
		return res;
	}
  public:
	BinaryIndexTree() { Clear(); }
	void Clear() { Mem(t1, 0), Mem(t2, 0), n = 0; }
	void BuildTree(Tp *a, int n_) {
		Clear();
		n = n_;
		rep(i, 1, n_) Add(i, a[i] - a[i - 1]);
	}
	void SegAdd(int l, int r, Tp v) { // 将区间 [l, r] 加上 v
		Add(l, v), Add(r + 1, -v);
	}
	Tp SegQuery(int l, int r) { // 查询区间 [l, r] 的区间和
		return Sum(r) - Sum(l - 1);
	}
};

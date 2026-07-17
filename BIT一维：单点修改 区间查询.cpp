#include "headers/basic.h"
template<typename Tp, const int N>
class BinaryIndexTree {
  private:
	Tp t[N];
	int n;
	Tp Sum(int p) { // 查询区间 [1, p] 的前缀和
		Tp res = 0;
		for (; p; p -= LowBit(p))
			res += t[p];
		return res;
	}
  public:
	BinaryIndexTree() { Clear(); }
	void Clear() { Mem(t, 0), n = 0; }
	void BuildTree(Tp *a, int n_) {
		Clear();
		n = n_;
		rep(i, 1, n) Add(i, a[i]);
	}
	void Add(int p, Tp v) { // 将点 p 加上 v
		for (; p <= n; p += LowBit(p))
			t[p] += v;
	}
	Tp SegQuery(int l, int r) { // 查询区间 [l, r] 的区间和
		return Sum(r) - Sum(l - 1);
	}
	void Resize(int n_) { n = n_; }
};

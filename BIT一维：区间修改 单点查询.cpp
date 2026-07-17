#include "headers/basic.h"
template<typename Tp, const int N>
class BinaryIndexTree {
  private:
	Tp t[N];
	int n;
	void Add(int p, Tp v) {
		while (p <= n)
			t[p] += v, p += Lowbit(p);
	}
  public:
	BinaryIndexTree() { Clear(); }
	void Clear() { Mem(t, 0), n = 0; }
	void BuildTree(Tp *a, int n_) {
		Clear();
		n = n_;
		rep(i, 1, n) Add(i, a[i] - a[i - 1]);
	}
	void SegAdd(int l, int r, Tp v) { // 将 [l, r] 加上 v
		Add(l, v), Add(r + 1, -v);
	}
	Tp query(int p) { // 查询 p 点的值
		Tp res = 0;
		while (p)
			res += t[p], p -= Lowbit(p);
		return res;
	}
};

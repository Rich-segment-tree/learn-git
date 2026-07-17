#include "headers/basic.h"
template<typename Tp, const int N, const int M>
class BinaryIndexTree {
  private:
	Tp t[N][M];
	Tp Sum(int x, int y) { // 求左上角为 (1, 1) 右下角为 (x, y) 的矩阵和
		Tp res = 0;
		int yy = y;
		while (x) {
			y = yy;
			while (y) {
				res += t[x][y];
				y -= LowBit(y);
			}
			x -= LowBit(x);
		}
		return res;
	}
  public:
	int n, m;
	BinaryIndexTree() { Clear(); }
	void Clear() { Mem(t, 0), n = m = 0; }
	void BuildTree(Tp *a, int n_, int m_) {
		Clear();
		n = n_, m = m_;
		rep(i, 1, n) rep(j, 1, m) Add(i, j, a[i][j]);
	}
	void Add(int x, int y, Tp v) { // 将点 (x, y) 加上v
		int yy = y;
		while (x <= n) {
			y = yy;
			while (y <= m) {
				t[x][y] += v;
				y += LowBit(y);
			}
			x += LowBit(x);
		}
	}
	Tp Query(int a, int b, int c, int d) { // 求左上角为 (a, b) 右下角为 (c, d) 的矩阵和
		return Sum(c, d) - Sum(c, b - 1) - Sum(a - 1, d) + Sum(a - 1, b - 1);
	}
};

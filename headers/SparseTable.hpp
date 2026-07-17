#ifndef Rich_SPARSETABLE
#define Rich_SPARSETABLE

namespace Rich {
template<class Tp, const int N, Tp(*func)(Tp, Tp)>
class SparseTable { // st表
  private:
	static constexpr int MAX_LOG = 20; // 2^20 > 1e6
	static int log2[1000005]; // 预计算log2值
	void WorkLog2() {
		if (log2[2] != 0) return; // 已初始化
		log2[0] = log2[1] = 0;
		for (int i = 2; i <= 1000000; ++i)
			log2[i] = log2[i >> 1] + 1;
	}
  public:
	Tp st[N][MAX_LOG + 1]; // st[i][j] 表示以 i 为起点, (2^j) 为长度的区间操作结果
	int n;
	SparseTable(int n_ = N - 1) : n(n_) {
		WorkLog2();
		Clear();
	}
	constexpr void Clear() noexcept {
		for (int i = 1; i <= n; ++i)
			for (int j = 0; j <= MAX_LOG; ++j)
				st[i][j] = 0;
	}
	void Resize(int n_) noexcept { n = n_; }
	void BuildST(Tp *a) {
		for (int i = 1; i <= n; ++i)
			st[i][0] = a[i];
		for (int j = 1; j <= MAX_LOG; ++j)
			for (int i = 1; i + (1 << j) - 1 <= n; ++i)
				st[i][j] = (*func)(st[i][j - 1], st[i + (1 << (j - 1))][j - 1]);
	}
	Tp Query(int l, int r) {
		int k = log2[r - l + 1];
		return (*func)(st[l][k], st[r - (1 << k) + 1][k]);
	}
};
template<class Tp, const int N, Tp(*func)(Tp, Tp)>
int SparseTable<Tp, N, func>::log2[1000005];
} // namespace Rich

#endif // Rich_SPARSETABLE

#include "headers/basic.h"
// rank1：系数矩阵中非零行的数量（主元的数量）。
int Main() {
	db a[10][10];
	int n = 0;
	int m = n + 1;
	rep(i, 1, n) rep(j, 1, m) cin >> a[i][j];
	int rank1 = 0, rank2 = 0;
	int col = 1; // 当前处理的列（从第1列开始）
	rep(i, 1, n) {
		if (col > n) // 所有列都处理完了
			break;
		int maxrow = i;
		rep(j, i, n) { // 寻找当前列中（从当前行开始）绝对值最大的行作为主元行
			if (abs(a[j][col]) > abs(a[maxrow][col]))
				maxrow = j;
		}
		if (Equal(a[maxrow][col], 0.0)) {
			++col;
			--i; // 保持当前行不变，继续处理下一列
			continue;
		}
		std::swap(a[maxrow], a[i]); // 交换主元行与当前行
		db div = a[i][col];
		per(j, m, 1) // i 行系数化 1
		a[i][j] /= div;
		rep(j, 1, n) { // 消去其他所有行的当前列元素（包括上方和下方）
			if (j == i || Equal(a[j][col], 0.0))
				continue;
			db tmp = a[j][col];
			rep(k, 1, m) // 行与行间做减法
			a[j][k] -= a[i][k] * tmp;
		}
		++rank1; // 解决了的主元的数量
		++col;
	}
	rank2 = rank1; // 矛盾行
	rep(i, 1, n) {
		bool all0 = true;
		rep(j, 1, n) {
			if (!Equal(a[i][j], 0.0)) {
				all0 = false;
				break;
			}
		}
		if (all0 && !Equal(a[i][m], 0.0)) {
			rank2++;
			break;
		}
	}
	if (rank1 < rank2) // 无解
		cout << -1 << '\n';
	else if (rank1 < n) // 多解
		cout << 0 << '\n';
	else {
		rep(i, 1, n)
		cout << "x" << i << '=' << std::fixed << std::setprecision(2) << a[i][m] << '\n';
	}
}

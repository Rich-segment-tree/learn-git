#include "headers/basic.h"
const int MAXN = 1e5 + 10;
int m, rk[MAXN], a[MAXN];
int Rank(int x) {
	return lower_bound(rk + 1, rk + m + 1, x) - rk;
}
int main() {
	// 复制一遍数组;
	sort(rk + 1, rk + m + 1);
	m = unique(rk + 1, rk + m + 1) - (rk + 1);
	return 0;
}
